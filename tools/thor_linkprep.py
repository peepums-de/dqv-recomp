#!/usr/bin/env python3
"""Thor native build: what the link needs besides the compiled objects
(docs/THOR_NATIVE.md; the Windows build's tools/pc_linkprep.py for ELF).

    thor_linkprep.py --out DIR --link "LINK COMMAND PREFIX" OBJECTS...

Game objects are NAME.o with NAME.fix.ll.map beside them (tools/thor_irfix.py).
Writes into DIR:
  pc_abs.s      every retail global as an absolute symbol at its address
                (the names the game's code uses: thor_irfix.py made each a
                declaration), and retail data no object defines
  pc_tables.cpp the module loader's tables: per module the globals placed
                at retail addresses (initial values, .bss), the static
                constructors in retail order, the guard variables
  pc_stubs.cpp  functions the game calls that nothing defines: each stops
                the game with its name ("not ported"), listed in missing.txt
  wrap.rsp      the link's --wrap options for the hooked functions
                (pc/hooks.txt): calls go to the hook, the hook calls __real_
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
import pc_linkprep  # noqa: E402  (retail_symbols)
import pc_objfix  # noqa: E402  (hooked)

UNDEF = re.compile(r"undefined symbol: (.+)$")


def trial_link(link, objs, gen, extra, libs):
    rsp = gen / "trial.rsp"
    rsp.write_text("\n".join(objs) + "\n", newline="\n")
    cmd = f'{link} -Wl,--error-limit=0 -Wl,--no-demangle {extra} -o {gen.as_posix()}/trial.so @{rsp.as_posix()} {libs}'
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    und = []
    for line in (r.stdout + r.stderr).splitlines():
        m = UNDEF.search(line)
        if m:
            und.append(m.group(1).strip())
    return sorted(set(und)), r


def sizes(objs):
    """__dqi_ symbol -> size, from the objects"""
    res = {}
    for k in range(0, len(objs), 200):
        r = subprocess.run(["llvm-nm", "-S", "--defined-only"] + objs[k:k + 200], capture_output=True, text=True, check=True)
        for line in r.stdout.splitlines():
            w = line.split()
            if len(w) == 4 and w[3].startswith("__dqi_"):
                res[w[3]] = int(w[1], 16)
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--link", required=True)
    ap.add_argument("--cc", required=True, help="the compile command for the generated files (prefix)")
    ap.add_argument("--libs", default="", help="the link's libraries (after the objects)")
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
    game = [o for o in objs if Path(o[:-2] + ".fix.ll.map").exists()]

    srcmods = pc_common.modules()
    xmap = pc_common.xmap_data()
    retail_size = {}
    for es in xmap.values():
        for name, addr, size, sec in es:
            retail_size.setdefault(addr, size)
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
    size_of = sizes(game)
    entries, ctors, decls, guards = {}, {}, [], {}
    abs_syms = {}  # use-symbol -> address
    problems = []
    for o in game:
        m = re.match(r"^build/[^/]+/obj/(.*)\.o$", Path(o).as_posix())
        src_rel = m.group(1)
        src = next((src_rel + e for e in (".cpp", ".c") if Path(src_rel + e).exists()), src_rel)
        src = alias.get(src, src)
        for line in Path(o[:-2] + ".fix.ll.map").read_text().splitlines():
            mod, addr, kind, init, use, *name = line.split()
            name = " ".join(name)
            if kind == "hook":
                continue
            if kind == "guard":
                guards.setdefault(mod, []).append(init)
                decls.append(f'extern "C" unsigned char {init}[];')
                continue
            if kind == "ctor":
                ctors.setdefault(mod, []).append((ctor_addr.get(src, 0xFFFFFFFF), int(addr, 16), init))
                decls.append(f'extern "C" void {init}();')
                continue
            addr = int(addr, 16)
            size = size_of.get(init)
            rsize = retail_size.get(addr, 0)
            if size is None:
                problems.append(f"{src}: {name}: no size for {init}")
                continue
            if size != rsize and rsize != 0 and not (size < rsize and use.startswith("__dqs_")):
                # (a file-local flag the optimiser shrank to a byte is fine: the
                # rest of the retail word stays 0)
                problems.append(f"{src}: {name}: {size:#x} bytes here, {rsize:#x} in retail at {addr:#010x}: "
                                "add it to thor/leave_native.txt")
            if abs_syms.get(use, addr) != addr:
                problems.append(f"{src}: {name}: {use} at {addr:#010x} and {abs_syms[use]:#010x}")
            abs_syms[use] = addr
            entries.setdefault(mod, []).append((addr, size, kind, init))
            if kind == "data":
                decls.append(f'extern "C" const unsigned char {init}[];')
    for p in problems:
        print(f"thor_linkprep: {p}")

    names = [m.name for m in srcmods]
    decls_pf = []
    retail = pc_linkprep.retail_symbols()
    f = body = io.StringIO()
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
    # retail data words that point to code, outside the globals set up here:
    # the native function's address goes there (weak: 0 when there is no
    # such function, and the word stays)
    covered = {}
    for mod, es in entries.items():
        covered[mod] = sorted((a0, a0 + sz) for a0, sz, kind, init in es)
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
            decls_pf.append(f'extern "C" void pf_{nfun}() __asm__("{name}") __attribute__((weak));')
            nfun += 1
        f.write("    {0, 0}\n};\n")
    f.write("\nconst PcModuleTable g_PcModules[] = {\n")
    for m in srcmods:
        lo = min(a0 for a0, b in m.sections.values())
        hi = max(b for a0, b in m.sections.values())
        f.write(f'    {{"{m.name}", g_{m.name}_globals, g_{m.name}_ctors, g_{m.name}_patches, 0x{lo:08x}, 0x{hi:08x}, g_{m.name}_guards}},\n')
    f.write("    {0, 0, 0, 0, 0, 0, 0}\n};\n")

    with open(gen / "pc_tables.cpp", "w", newline="\n") as f:
        f.write("// generated by tools/thor_linkprep.py: the module loader's tables (docs/PC.md)\n")
        f.write('#include "pc_modules.h"\n\n')
        f.write("\n".join(sorted(set(decls))) + "\n")
        f.write("\n".join(decls_pf) + "\n\n")
        f.write(body.getvalue())

    # the hooked functions: wrapped by the link
    hooks = sorted(n[1:] if n.startswith("_") else n for n in pc_objfix.hooked())
    (gen / "wrap.rsp").write_text("".join(f"-Wl,--wrap={h}\n" for h in hooks), newline="\n")

    def write_abs(extra):
        with open(gen / "pc_abs.s", "w", newline="\n") as f:
            f.write("@ generated by tools/thor_linkprep.py: the game's globals at their retail addresses\n")
            for sym, addr in sorted(list(abs_syms.items()) + extra):
                f.write(f'.globl "{sym}"\n.set "{sym}", 0x{addr:08x}\n')

    def compile_gen():
        for g in ("pc_abs.s", "pc_tables.cpp", "pc_stubs.cpp"):
            src = gen / g
            obj = gen / (g.rsplit(".", 1)[0] + ".o")
            subprocess.run(f"{a.cc} -c -o {obj.as_posix()} {src.as_posix()}", shell=True, check=True)

    # ---- undefined symbols: a trial link with empty stubs
    write_abs([])
    (gen / "pc_stubs.cpp").write_text("// generated by tools/thor_linkprep.py\n", newline="\n")
    compile_gen()
    others = [o for o in objs if not o.startswith(gen.as_posix())]
    gen_objs = [f"{gen.as_posix()}/{g}.o" for g in ("pc_abs", "pc_tables", "pc_stubs")]
    und, r = trial_link(a.link, others + gen_objs, gen, f"@{(gen / 'wrap.rsp').as_posix()}", a.libs)
    # (a trial link that fails for another reason found nothing: stop, or the
    # tables would be written without the retail data and the stubs)
    other = [l for l in (r.stdout + r.stderr).splitlines()
             if "error:" in l and "undefined symbol" not in l and "linker command failed" not in l
             and "too many errors" not in l]
    if other:
        print("thor_linkprep: the trial link failed:")
        for l in other[:20]:
            print("  " + l)
        sys.exit(1)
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
    data_abs, funcs, unknown = [], [], []
    for name in und:
        base = name
        for pre in ("__real_", "__wrap_"):
            if base.startswith(pre):
                base = base[len(pre):]
        info = retail.get(name)
        if info is None and name.startswith("data_"):
            try:
                info = (int(name[5:13], 16), "data", "?")
            except ValueError:
                pass
        if info is not None and info[1].startswith(("data", "bss")):
            data_abs.append((name, info[0]))
        elif info is not None:
            funcs.append((name, info))
        else:
            unknown.append(name)
    dmn = pc_common.demangle([f for f, _ in funcs] + unknown)
    # (as pc_linkprep: a function table left at its retail address crashes at the first call)
    tables = [n for n, _ in data_abs if n.startswith("_ZTV")]
    if tables:
        sys.exit("linkprep: function tables no object defines: " + ", ".join(tables))
    write_abs(data_abs)
    with open(gen / "pc_stubs.cpp", "w", newline="\n") as f:
        f.write("// generated by tools/thor_linkprep.py: game functions with no native version\n")
        f.write('extern "C" void pc_not_ported(const char* name, unsigned addr) __attribute__((noreturn));\n\n')
        for i, name in enumerate([c for c, _ in funcs] + unknown):
            info = dict(funcs).get(name)
            addr = info[0] if info else 0
            pretty = dmn.get(name, name).replace('"', "'")
            f.write(f'extern "C" void dq_stub_{i}() __asm__("{name}");\n')
            f.write(f'extern "C" void dq_stub_{i}() {{ pc_not_ported("{pretty}", 0x{addr:08x}); }}\n')
    with open(gen / "missing.txt", "w", newline="\n") as f:
        for name, (addr, kind, mod) in funcs:
            f.write(f"{addr:08x} {mod} {dmn.get(name, name)}\n")
        for name in unknown:
            f.write(f"-------- ? {dmn.get(name, name)}\n")
    compile_gen()  # (again, with the retail data and the stubs)
    (gen / "trial.log").write_text(r.stdout + r.stderr, newline="\n")
    print(f"thor_linkprep: {sum(len(v) for v in entries.values())} globals at retail addresses, "
          f"{sum(len(v) for v in ctors.values())} constructors, {len(data_abs)} retail data, "
          f"{len(funcs)} functions not ported, {len(unknown)} unknown symbols (missing.txt)")


if __name__ == "__main__":
    main()
