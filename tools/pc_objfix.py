#!/usr/bin/env python3
"""PC build: puts a game object's globals at their retail addresses
(docs/PC.md, "Globals at retail addresses").

    pc_objfix.py IN.o OUT.o --map build/eur/arm9.o.xMAP

For each named global the object defines (clang COFF, -fdata-sections:
one section each) that the matching build's link map places at a retail
address, the symbol becomes absolute at that address, so every reference
to it (the object's own included) goes there. Its compiled definition
stays under a new name, __dqi_<n>_<object>, for the module loader to copy
as the initial value. OUT.o.map lists them:

    module addr size kind init-symbol native-name

kind: data (copy the initial value) or bss (cleared by the loader).
Globals the map does not have (literals, vtables, guard variables, PC-only
ones) are left alone. A size that differs from the retail one is reported
(a layout difference) and the global is left native.
"""
import argparse
import os
import hashlib
import pickle
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import pc_common  # noqa: E402

SCN_CODE, SCN_IDATA, SCN_UDATA, SCN_LNK_COMDAT = 0x20, 0x40, 0x80, 0x1000
CACHE = Path("build") / os.environ.get("DQV_PC_BUILD", "pc") / "xmap.pickle"  # (the build folder's)


def load_map(path):
    """(xmap by object basename, source -> module, source -> ranges)"""
    key = (Path(path).stat().st_mtime_ns, 2)  # (2: dsd's gap objects in the map)
    if CACHE.exists():
        try:
            with open(CACHE, "rb") as f:
                c = pickle.load(f)
            if c["key"] == key:
                return c["xmap"], c["srcmod"], c["ranges"]
        except Exception:
            pass
    xmap = pc_common.xmap_data(path)
    srcmod, ranges = {}, {}
    for m in pc_common.modules():
        for src, secs in m.files.items():
            srcmod[src] = m.name
            ranges[src] = [(s, e) for _, s, e in secs]
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    # (one temp file per process: parallel jobs build the cache at the same time;
    # one that loses the rename keeps its own result)
    tmp = CACHE.with_suffix(".tmp%d" % os.getpid())
    try:
        with open(tmp, "wb") as f:
            pickle.dump({"key": key, "xmap": xmap, "srcmod": srcmod, "ranges": ranges}, f)
        tmp.replace(CACHE)
    except OSError:
        try:
            tmp.unlink()
        except OSError:
            pass
    return xmap, srcmod, ranges




class Coff:
    def __init__(self, data):
        self.data = bytearray(data)
        (self.machine, self.nsec, _, self.symptr, self.nsym, self.opt, _) = struct.unpack_from("<HHIIIHH", data, 0)
        if self.machine == 0 and self.nsec == 0xFFFF:
            raise SystemExit("bigobj COFF is not handled")
        self.strtab = bytes(data[self.symptr + 18 * self.nsym:])
        self.sections = []
        for i in range(self.nsec):
            off = 20 + self.opt + 40 * i
            name = bytes(data[off:off + 8]).rstrip(b"\0").decode("latin-1")
            if name.startswith("/"):
                name = self.string(int(name[1:]))
            size, = struct.unpack_from("<I", data, off + 16)
            chars, = struct.unpack_from("<I", data, off + 36)
            self.sections.append((name, size, chars))
        self.syms = []  # [index, name, value, secnum, type, cls, naux]
        i = 0
        while i < self.nsym:
            off = self.symptr + 18 * i
            raw = bytes(data[off:off + 8])
            if raw[:4] == b"\0\0\0\0":
                name = self.string(struct.unpack_from("<I", raw, 4)[0])
            else:
                name = raw.rstrip(b"\0").decode("latin-1")
            value, secnum, typ, cls, naux = struct.unpack_from("<IhHBB", data, off + 8)
            self.syms.append([i, name, value, secnum, typ, cls, naux])
            i += 1 + naux

    def string(self, off):
        end = self.strtab.index(b"\0", off)
        return self.strtab[off:end].decode("latin-1")



def demangle(names):
    return pc_common.demangle(names, coff=True)


def candidate(native, entries):
    """the retail entry for a demangled native name"""
    exact = [e for e in entries if e[0] == native]
    if len(exact) == 1:
        return exact[0]
    if "::" in native and ")::" in native:
        # a function's local static: mwcc names it name$N
        local = native.rsplit("::", 1)[1]
        loc = [e for e in entries if e[0].split("$")[0] == local and "$" in e[0]]
        if len(loc) == 1:
            return loc[0]
        return None
    if native.startswith("(anonymous namespace)::"):
        return candidate(native[len("(anonymous namespace)::"):], entries)
    return exact[0] if exact else None


def hooked():
    """pc/hooks.txt: the game functions the PC's hooks replace (COFF names)"""
    p = Path("pc/hooks.txt")
    if not p.exists():
        return set()
    return {l.split("#")[0].split()[0] for l in p.read_text().splitlines() if l.split("#")[0].split()}


def hook_rename(coff, names):
    """A hooked function's definition becomes __real_<name>; every reference in
    the object (calls within it, vtables) goes to <name> (a new undefined
    symbol), which the PC's hook defines"""
    targets = [s for s in coff.syms if s[1] in names and s[3] > 0]
    if not targets:
        return []
    data = coff.data
    strtab = bytearray(coff.strtab)
    symtab = bytearray(data[coff.symptr:coff.symptr + 18 * coff.nsym])
    remap = {}
    nsym = coff.nsym
    for idx, name, value, secnum, typ, cls, naux in targets:
        off = len(strtab)
        strtab += ("___real_" + name[1:]).encode() + b"\0"  # the C name __real_<C name>
        struct.pack_into("<II", symtab, 18 * idx, 0, off)
        symtab[18 * idx + 16] = 2  # external (a file's static function too: the hook calls it)
        # the original name, undefined (external)
        off2 = len(strtab)
        strtab += name.encode() + b"\0"
        symtab += struct.pack("<IIIhHBB", 0, off2, 0, 0, 0x20, 2, 0)
        remap[idx] = nsym
        nsym += 1
    # relocations to the old index -> the undefined name
    for i, (sname, ssize, chars) in enumerate(coff.sections):
        hdr = 20 + coff.opt + 40 * i
        rptr, = struct.unpack_from("<I", data, hdr + 24)
        nrel, = struct.unpack_from("<H", data, hdr + 32)
        for r in range(nrel):
            o = rptr + 10 * r
            symi, = struct.unpack_from("<I", data, o + 4)
            if symi in remap:
                struct.pack_into("<I", data, o + 4, remap[symi])
    struct.pack_into("<I", strtab, 0, len(strtab))
    out = data[:coff.symptr] + symtab + strtab
    struct.pack_into("<I", out, 12, nsym)
    coff.data = out
    coff.nsym = nsym
    coff.strtab = bytes(strtab)
    return [t[1] for t in targets]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("inp")
    ap.add_argument("out")
    ap.add_argument("--map", required=True)
    a = ap.parse_args()

    obj = Path(a.inp)
    # build/<name>/obj/<source>.o -> <source>
    # (any build folder: DQV_PC_BUILD)
    rel = pc_common.obj_source(obj)
    src = None
    for ext in (".cpp", ".c"):
        if Path(rel + ext).exists():
            src = rel + ext
            break
    xmap, srcmod, ranges = load_map(a.map)
    alias = pc_common.aliases()
    standin = pc_common.standins().get(src)
    src = alias.get(src, src)  # a copy in pc/game/ stands for its original
    coff = Coff(Path(a.inp).read_bytes())
    module = srcmod.get(src)
    lines, problems = [], []
    if standin is not None:
        # a stand-in for code not decompiled yet (pc/datamap.txt "@module"):
        # its globals by name in any of the module's objects, dsd's gap
        # objects included (whose sizes are only the distance to dsd's next
        # label: not checked)
        module = standin[0]
        mod = next(m for m in pc_common.modules() if m.name == module)
        rr = [r for n0, r in mod.sections.items() if n0 in (".data", ".rodata", ".bss")]
        entries = [e for es in xmap.values() for e in es if any(s <= e[1] < t for s, t in rr)]

    if module is not None:
        if standin is None:
            entries = xmap.get(Path(src).with_suffix(".o").name, [])
            rr = ranges.get(src, [])
            inrange = [e for e in entries if any(s <= e[1] < t for s, t in rr)]
            if inrange:
                entries = inrange
        # the data symbols this object defines, by section
        persec = {}
        for s in coff.syms:
            idx, name, value, secnum, typ, cls, naux = s
            if secnum <= 0 or cls not in (2, 3) or naux:
                continue
            sname, ssize, chars = coff.sections[secnum - 1]
            if chars & SCN_CODE or not chars & (SCN_IDATA | SCN_UDATA):
                continue
            if sname.startswith(".debug") or sname.startswith(".llvm"):
                continue
            persec.setdefault(secnum, []).append(s)
        cand = []
        for secnum, syms in persec.items():
            for s in syms:
                n = s[1]
                if n.startswith("__ZTV") or n.startswith("__ZTI") or n.startswith("__ZTS") or n.startswith("__ZGV") \
                        or n.startswith("__real@") or n.startswith("__xmm@") or n.startswith(".") or n.startswith("@"):
                    continue
                cand.append((s, len(syms) == 1))
        names = demangle([s[1] for s, _ in cand])
        new_syms = []
        for (s, alone), dn in zip(cand, names):
            idx, name, value, secnum, typ, cls, naux = s
            want = alias.get(dn, dn)
            e = candidate(want, entries)
            if e is None:
                continue
            rname, raddr, rsize, rsec = e
            sname, ssize, chars = coff.sections[secnum - 1]
            if not alone or value != 0:
                problems.append(f"{src}: {dn}: shares its section, left native")
                continue
            if ssize != rsize and rsize != 0 and not (ssize < rsize and cls == 3) and standin is None:
                # (a file-local flag the optimiser shrank to a byte is fine: the
                # rest of the retail word stays 0)
                problems.append(f"{src}: {dn}: {ssize:#x} bytes here, {rsize:#x} in retail at {raddr:#010x}: left native")
                continue
            kind = "bss" if chars & SCN_UDATA else "data"
            tag = hashlib.md5(src.encode()).hexdigest()[:8]
            init = f"__dqi_{tag}_{raddr:08x}"
            # the original symbol: absolute at the retail address
            off = coff.symptr + 18 * idx
            struct.pack_into("<Ih", coff.data, off + 8, raddr, -1)
            new_syms.append((init, value, secnum))
            lines.append(f"{module} {raddr:08x} {ssize:x} {kind} {init if kind == 'data' else '-'} {dn}")
        # the guard variables of function-local statics (clang's own, not at
        # retail addresses): an overlay's are cleared when it loads, as the
        # DS's live in the overlay's memory
        if not module.startswith("ov"):
            guards = []
        else:
            guards = [s for s in coff.syms if s[1].startswith("__ZGV") and s[3] > 0 and not s[6]]
        for g in guards:
            name = f"__dqg_{hashlib.md5(src.encode()).hexdigest()[:8]}_{g[0]}"
            new_syms.append((name, g[2], g[3]))
            lines.append(f"{module} 00000000 1 guard {name} {g[1]}")
        # static constructors: out of the C runtime's list (.ctors), named for
        # the module loader, which runs them in the retail order
        tag = hashlib.md5(src.encode()).hexdigest()[:8]
        k = 0
        for i, (sname, ssize, chars) in enumerate(coff.sections):
            if sname != ".ctors":
                continue
            hdr = 20 + coff.opt + 40 * i
            coff.data[hdr:hdr + 8] = b".dqctor\0"
            rptr, = struct.unpack_from("<I", coff.data, hdr + 24)
            nrel, = struct.unpack_from("<H", coff.data, hdr + 32)
            for r in range(nrel):
                va, symi, typ = struct.unpack_from("<IIH", coff.data, rptr + 10 * r)
                target = next(s for s in coff.syms if s[0] == symi)
                name = f"__dqctor_{tag}_{k}"
                k += 1
                new_syms.append((name, target[2], target[3]))
                lines.append(f"{module} {va:08x} 0 ctor {name} {target[1]}")
        # append the new symbols (external, in the old sections)
        if new_syms:
            symtab = bytearray(coff.data[coff.symptr:coff.symptr + 18 * coff.nsym])
            strtab = bytearray(coff.strtab)
            for init, value, secnum in new_syms:
                off = len(strtab)
                strtab += ("_" + init).encode() + b"\0"
                symtab += struct.pack("<IIIhHBB", 0, off, value, secnum, 0, 2, 0)
            struct.pack_into("<I", strtab, 0, len(strtab))
            out = coff.data[:coff.symptr] + symtab + strtab
            struct.pack_into("<I", out, 12, coff.nsym + len(new_syms))
            coff.data = out
    # hooks (after the symbol table's other changes: it reparses the result)
    names = hooked()
    if names:
        coff = Coff(bytes(coff.data))
        for n in hook_rename(coff, names):
            lines.append(f"{module or '-'} 00000000 0 hook - {n}")
    Path(a.out).write_bytes(coff.data)
    Path(a.out + ".map").write_text("".join(l + "\n" for l in lines), newline="\n")
    Path(a.out + ".problems").write_text("".join(p + "\n" for p in problems), newline="\n")


if __name__ == "__main__":
    main()
