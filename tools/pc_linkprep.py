#!/usr/bin/env python3
"""PC build: what the link needs besides the compiled objects (docs/PC.md).

    pc_linkprep.py --out DIR --link "LINK COMMAND PREFIX" OBJECTS...

Writes into DIR:
  pc_abs.s     retail data the game refers to but no PC object defines
               (data in ranges not decompiled yet): absolute symbols at
               their retail addresses (the module loader copies the ROM's
               bytes there)
  pc_tables.cpp the module loader's tables: per module the globals placed
               at retail addresses (initial values, .bss) and the static
               constructors in retail order
  pc_stubs.cpp functions the game calls that no PC object defines: each
               stops the game with its name ("not ported"), listed in
               DIR/missing.txt with its retail address
A trial link finds the undefined symbols.
"""
import argparse
import io
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import pc_common  # noqa: E402

UNDEF = re.compile(r"undefined symbol: (.+)$")


def retail_symbols():
    """name -> (addr, kind, module) from every module's symbols.txt"""
    res = {}
    for m in pc_common.modules():
        p = m.delinks.parent / "symbols.txt"
        for line in p.read_text().splitlines():
            parts = line.split()
            if len(parts) < 3:
                continue
            name = parts[0]
            kind = parts[1].split(":", 1)[1] if ":" in parts[1] else parts[1]
            addr = next((int(x[5:], 16) for x in parts if x.startswith("addr:")), None)
            if addr is not None:
                res.setdefault(name, (addr, kind, m.name))
    return res


def trial_link(link, objs, gen):
    rsp = gen / "trial.rsp"
    rsp.write_text("\n".join(objs) + "\n", newline="\n")
    cmd = f'{link} -Wl,--error-limit=0 -Wl,--no-demangle -o {gen.as_posix()}/trial.exe @{rsp.as_posix()}'
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    und = []
    for line in (r.stdout + r.stderr).splitlines():
        m = UNDEF.search(line)
        if m:
            und.append(m.group(1).strip())
    return sorted(set(und)), r


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--link", required=True)
    ap.add_argument("objs", nargs="+")
    a = ap.parse_args()
    gen = Path(a.out)
    gen.mkdir(parents=True, exist_ok=True)
    objs = []
    for o in a.objs:
        if o.startswith("@"):
            objs += [l for l in Path(o[1:]).read_text().split() if l]
        else:
            objs.append(o)
    game = [o for o in objs if o.endswith(".fix.o")]
    # what pc_objfix could not place at its retail address (left native): shown
    # here, where every build sees it (docs/PC.md)
    for o in game:
        pr = Path(o + ".problems")
        if pr.exists():
            for line in pr.read_text().splitlines():
                if line.strip():
                    print(f"pc_objfix: {line}")

    # ---- tables
    srcmods = pc_common.modules()
    ctor_addr = {}
    for m in srcmods:
        for src, secs in m.files.items():
            for sec, s, e in secs:
                if sec == ".ctor":
                    ctor_addr[src] = s
    alias = pc_common.aliases()
    for src, (mod, slot) in pc_common.standins().items():
        if slot is not None:
            ctor_addr[src] = slot
    entries, ctors, decls, guards = {}, {}, [], {}
    for o in game:
        src_rel = pc_common.obj_source(o, ".fix.o")
        src = next((src_rel + e for e in (".cpp", ".c") if Path(src_rel + e).exists()), src_rel)
        src = alias.get(src, src)
        for line in Path(o + ".map").read_text().splitlines():
            mod, addr, size, kind, init, *name = line.split()
            if kind == "hook":
                continue
            if kind == "guard":
                guards.setdefault(mod, []).append(init)
                decls.append(f'extern "C" unsigned char {init}[];')
                continue
            if kind == "ctor":
                ctors.setdefault(mod, []).append((ctor_addr.get(src, 0xFFFFFFFF), int(addr, 16), init))
                decls.append(f'extern "C" void {init}();')
            else:
                entries.setdefault(mod, []).append((int(addr, 16), int(size, 16), kind, init))
                if kind == "data":
                    decls.append(f'extern "C" const unsigned char {init}[];')
    names = [m.name for m in srcmods]
    decls_pf = []
    retail = retail_symbols()
    f = body = io.StringIO()  # (the tables, written into pc_tables.cpp below)
    for mod in names:
        es = sorted(entries.get(mod, []))
        f.write(f"static const PcGlobal g_{mod}_globals[] = {{\n")
        for addr, size, kind, init in es:
            f.write(f"    {{0x{addr:08x}, 0x{size:x}, {init if kind == 'data' else '0'}}},\n")
        f.write("    {0, 0, 0}\n};\n")
        cs = sorted(ctors.get(mod, []))
        f.write(f"static unsigned char* const g_{mod}_guards[] = {{\n")
        for g in guards.get(mod, []):
            f.write(f"    {g},\n")
        f.write("    0\n};\n")
        f.write(f"static void (*const g_{mod}_ctors[])() = {{\n")
        for _, _, init in cs:
            f.write(f"    {init},\n")
        f.write("    0\n};\n")
    # retail data words that point to code, outside the globals the PC sets
    # up: the native function's address goes there (weak: 0 when the PC
    # has no such function, and the word stays)
    covered = {}
    for mod, es in entries.items():
        covered[mod] = sorted((a, a + sz) for a, sz, kind, init in es)
    retail_by_addr = {}
    for name, (addr, kind, mname) in retail.items():
        if kind.startswith("function"):
            retail_by_addr[(mname, addr & ~1)] = name
    nfun = 0
    for m in srcmods:
        data = [(s0, e0) for n0, (s0, e0) in m.sections.items() if n0 in (".data", ".rodata", ".ctor", ".bss")]
        cov = covered.get(m.name, [])
        rows = []
        for line in (m.delinks.parent / "relocs.txt").read_text().splitlines():
            mm = re.match(r"from:0x([0-9a-f]+) kind:load to:0x([0-9a-f]+) module:(\S+)", line)
            if not mm:
                continue
            fr, to, tm = int(mm.group(1), 16), int(mm.group(2), 16), mm.group(3)
            if not any(s0 <= fr < e0 for s0, e0 in data) or any(s0 <= fr < e0 for s0, e0 in cov):
                continue
            name = retail_by_addr.get((tm, to & ~1))
            if name is None:
                continue
            rows.append((fr, name))
        f.write(f"static const PcPatch g_{m.name}_patches[] = {{\n")
        for fr, name in rows:
            f.write(f"    {{0x{fr:08x}, (const void*)&pf_{nfun}}},\n")
            decls_pf.append(f'extern "C" void pf_{nfun}() __asm__("_{name}") __attribute__((weak));')
            nfun += 1
        f.write("    {0, 0}\n};\n")
    f.write("\nconst PcModuleTable g_PcModules[] = {\n")
    for m in srcmods:
        lo = min(a for a, b in m.sections.values())
        hi = max(b for a, b in m.sections.values())
        f.write(f'    {{"{m.name}", g_{m.name}_globals, g_{m.name}_ctors, g_{m.name}_patches, 0x{lo:08x}, 0x{hi:08x}, g_{m.name}_guards}},\n')
    f.write("    {0, 0, 0, 0, 0, 0, 0}\n};\n")

    with open(gen / "pc_tables.cpp", "w", newline="\n") as f:
        f.write("// generated by tools/pc_linkprep.py: the module loader's tables (docs/PC.md)\n")
        f.write('#include "pc_modules.h"\n\n')
        f.write("\n".join(sorted(set(decls))) + "\n")
        f.write("\n".join(decls_pf) + "\n\n")
        f.write(body.getvalue())

    # ---- undefined symbols: a trial link with empty stubs
    (gen / "pc_abs.s").write_text("# generated by tools/pc_linkprep.py\n", newline="\n")
    (gen / "pc_stubs.cpp").write_text("// generated by tools/pc_linkprep.py\n", newline="\n")
    for g in ("pc_abs", "pc_tables", "pc_stubs"):
        src = gen / (g + (".s" if g == "pc_abs" else ".cpp"))
        subprocess.run(f"clang++ --target=i686-w64-mingw32 -c -Ipc/include/host -Ipc/include -Ipc/host -o {gen.as_posix()}/{g}.o {src.as_posix()}",
                       shell=True, check=True)
    others = [o for o in objs if not o.startswith(gen.as_posix())]
    und, r = trial_link(a.link, others + [f"{gen.as_posix()}/{g}.o" for g in ("pc_abs", "pc_tables", "pc_stubs")], gen)
    # the matching link's constants (its linker script: the arenas, stacks, overlay ids)
    consts = {}
    for lcf_line in Path("build/eur/arm9.lcf").read_text().splitlines():
        mm = re.match(r"\s*(unk_\w+|OVERLAY_\d+_ID)\s*=\s*(0x[0-9a-fA-F]+|\d+);", lcf_line)
        if mm:
            consts[mm.group(1)] = int(mm.group(2), 0)
    for al in Path("config/eur/aliases.txt").read_text().splitlines():
        al = al.split("#")[0].split()
        if len(al) == 3 and al[1] in retail:
            retail[al[0]] = (retail[al[1]][0] + int(al[2], 0), "data", retail[al[1]][2])
    for cn, cv in consts.items():
        retail[cn] = (cv, "data", "const")
    by_name = {}
    for n, v in retail.items():
        by_name.setdefault(n, v)
    data_abs, funcs, unknown = [], [], []
    for coff in und:
        name = coff[1:] if coff.startswith("_") else coff
        info = retail.get(name)
        if info is None and name.startswith("data_"):
            try:
                info = (int(name[5:13], 16), "data", "?")
            except ValueError:
                pass
        if info is not None and info[1].startswith(("data", "bss")):
            data_abs.append((coff, info))
        elif info is not None:
            funcs.append((coff, info))
        else:
            unknown.append(coff)
    # (a class's function table at its retail address holds the DS's code addresses: the
    # first call through it crashes, as the casino's slot menu did; its unit must define it)
    tables = [coff for coff, _ in data_abs if coff.startswith("__ZTV")]
    if tables:
        sys.exit("linkprep: function tables no PC object defines: " + ", ".join(tables))
    dmn = pc_common.demangle([c[1:] if c.startswith("__Z") else c for c in [f for f, _ in funcs] + unknown])
    with open(gen / "pc_abs.s", "w", newline="\n") as f:
        f.write("# generated by tools/pc_linkprep.py: retail data no PC object defines\n")
        for coff, (addr, kind, mod) in data_abs:
            f.write(f".globl {coff}\n.set {coff}, 0x{addr:08x}\n")
    with open(gen / "pc_stubs.cpp", "w", newline="\n") as f:
        f.write("// generated by tools/pc_linkprep.py: game functions with no PC version yet\n")
        f.write('extern "C" void pc_not_ported(const char* name, unsigned addr) __attribute__((noreturn));\n\n')
        for i, coff in enumerate([c for c, _ in funcs] + unknown):
            info = dict(funcs).get(coff)
            addr = info[0] if info else 0
            pretty = dmn.get(coff[1:] if coff.startswith("__Z") else coff, coff).replace('"', "'")
            f.write(f'extern "C" void dq_stub_{i}() __asm__("{coff}");\n')
            f.write(f'extern "C" void dq_stub_{i}() {{ pc_not_ported("{pretty}", 0x{addr:08x}); }}\n')
    with open(gen / "missing.txt", "w", newline="\n") as f:
        for coff, (addr, kind, mod) in funcs:
            f.write(f"{addr:08x} {mod} {dmn.get(coff[1:] if coff.startswith('__Z') else coff, coff)}\n")
        for coff in unknown:
            f.write(f"-------- ? {dmn.get(coff[1:] if coff.startswith('__Z') else coff, coff)}\n")
    print(f"linkprep: {sum(len(v) for v in entries.values())} globals at retail addresses, "
          f"{sum(len(v) for v in ctors.values())} constructors, {len(data_abs)} retail data, "
          f"{len(funcs)} functions not ported, {len(unknown)} unknown symbols (missing.txt)")


if __name__ == "__main__":
    main()
