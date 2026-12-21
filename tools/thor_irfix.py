#!/usr/bin/env python3
"""Thor native build: puts a game file's globals at their retail addresses
(docs/THOR_NATIVE.md; the Windows build's tools/pc_objfix.py does the same
on COFF objects).

    thor_irfix.py IN.ll OUT.ll --src SOURCE --map build/eur/arm9.o.xMAP

IN.ll is clang's LLVM text for one game file. For each named global it
defines that the matching build's link map places at a retail address:

  - the definition is renamed __dqi_<tag>_<addr> (the initial value, which
    the module loader copies to the retail address);
  - the global's own name becomes a declaration, so every use goes through
    the linker to an absolute symbol at the retail address (the link
    defines it: tools/thor_linkprep.py). A file-local global (static) gets
    the unique name __dqs_<tag>_<addr> first.

Also: the file's static constructor leaves clang's list and is named
__dqctor_<tag>_<n> for the module loader, which runs them in the retail
order; an overlay's guard variables are named __dqg_<tag>_<n> (cleared
when the overlay loads); a hooked file-local function (pc/hooks.txt)
becomes global so that the link can wrap it.

OUT.ll.map lists what was done, a line each:
    module addr kind symbol use-symbol native-name
kind: data, bss (symbol: the initial value; use-symbol: the name the code
uses, absolute at addr in the link), ctor, guard, hook (no use-symbol).
"""
import argparse
import hashlib
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import pc_common  # noqa: E402
import pc_objfix  # noqa: E402  (load_map, candidate)

NAME = r'(?:[-a-zA-Z$._0-9]+|"[^"]*")'
DEF = re.compile(r'^@(' + NAME + r') = (.*?)\b(global|constant) (.*)$')
LINKAGES = ("internal", "private", "linkonce_odr", "weak_odr", "linkonce", "weak", "common", "available_externally")
DROP = LINKAGES + ("dso_local", "hidden", "protected", "unnamed_addr", "local_unnamed_addr")
SKIP = ("_ZTV", "_ZTI", "_ZTS", "_ZGV", "llvm.", ".str", "__const.", "switch.table", ".compoundliteral")


def uses(name):
    """a pattern for @name as a whole token"""
    return re.compile(r'@' + re.escape(name) + r'(?![-a-zA-Z$._0-9])')


def hooked_elf():
    return {n[1:] if n.startswith("_") else n for n in pc_objfix.hooked()}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("inp")
    ap.add_argument("out")
    ap.add_argument("--src", required=True)
    ap.add_argument("--map", required=True)
    a = ap.parse_args()

    src_file = a.src
    xmap, srcmod, ranges = pc_objfix.load_map(a.map)
    alias = pc_common.aliases()
    src = alias.get(src_file, src_file)  # a copy in pc/game/ stands for its original
    module = srcmod.get(src)
    tag = hashlib.md5(src.encode()).hexdigest()[:8]
    text = Path(a.inp).read_text(encoding="utf-8", errors="surrogateescape")
    lines = text.split("\n")
    out_map = []
    native_only = set()
    ln = Path("thor/leave_native.txt")
    if ln.exists():
        native_only = {l.split("#")[0].strip() for l in ln.read_text().splitlines() if l.split("#")[0].strip()}
    renames = []   # (pattern, new name) applied to the whole text at the end
    decls = []

    # ---- the globals
    if module is not None:
        entries = xmap.get(Path(src).with_suffix(".o").name, [])
        rr = ranges.get(src, [])
        inrange = [e for e in entries if any(s <= e[1] < t for s, t in rr)]
        if inrange:
            entries = inrange
        cand = []
        for i, line in enumerate(lines):
            if not line.startswith("@"):
                continue
            m = DEF.match(line)
            if not m:
                continue
            name, attrs, kind, rest = m.groups()
            words = attrs.split()
            if "external" in words or "extern_weak" in words or "appending" in words or "thread_local" in attrs:
                continue
            bare = name.strip('"')
            if bare.startswith(SKIP):
                continue
            cand.append((i, name, bare, words, kind, rest))
        dm = pc_common.demangle([c[2] for c in cand])
        used_addr = set()
        for i, name, bare, words, kind, rest in cand:
            native = dm[bare]
            # clang's own suffixes on a split or duplicated static (.0, .1): not a retail global
            want = alias.get(native, native)
            if want in native_only:
                continue
            e = pc_objfix.candidate(want, entries)
            if e is None:
                continue
            rname, raddr, rsize, rsec = e
            if raddr in used_addr:
                continue
            used_addr.add(raddr)
            init = f"__dqi_{tag}_{raddr:08x}"
            bss = rest.startswith("zeroinitializer") or re.match(r"^\S+ (zeroinitializer|0|null|0\.0+e\+00)(,|$)", rest) is not None
            # the type is everything up to the initializer; a declaration does not need it
            keep = [w for w in words if w not in DROP]
            new_rest = re.sub(r", comdat(\([^)]*\))?", "", rest)
            lines[i] = f"@{init} = {' '.join(keep)}{' ' if keep else ''}{kind} {new_rest}"
            local = "internal" in words or "private" in words
            if local:
                uniq = f"__dqs_{tag}_{raddr:08x}"
                renames.append((uses(name), "@" + uniq))
                decls.append(f"@{uniq} = external global [0 x i8], align 1")
            else:
                uniq = bare
                decls.append(f"@{name} = external global [0 x i8], align 1")
            out_map.append(f"{module} {raddr:08x} {'bss' if bss else 'data'} {init} {uniq} {native}")

    # ---- guard variables of an overlay's function-local statics
    if module is not None and module.startswith("ov"):
        k = 0
        for i, line in enumerate(lines):
            m = re.match(r'^@(' + NAME + r') = (internal|linkonce_odr|weak_odr) (.*)$', line)
            if not m or not m.group(1).strip('"').startswith("_ZGV"):
                continue
            g = f"__dqg_{tag}_{k}"
            k += 1
            rest = re.sub(r", comdat(\([^)]*\))?", "", m.group(3))
            rest = re.sub(r"\b(dso_local|hidden|unnamed_addr|local_unnamed_addr) ", "", rest)
            lines[i] = f"@{m.group(1)} = {rest}"
            renames.append((uses(m.group(1)), "@" + g))
            out_map.append(f"{module} 00000000 guard {g} - {m.group(1)}")

    # ---- static constructors
    k = 0
    for i, line in enumerate(lines):
        # (a file of no module keeps clang's list: the library's own start-up runs it)
        if module is None or not line.startswith("@llvm.global_ctors"):
            continue
        for fn in re.findall(r"\{ i32 \d+, ptr @(" + NAME + r"), ptr [^}]*\}", line):
            c = f"__dqctor_{tag}_{k}"
            k += 1
            renames.append((uses(fn), "@" + c))
            out_map.append(f"{module or '-'} {k - 1:08x} ctor {c} - {fn}")
            for j, l2 in enumerate(lines):
                if l2.startswith("define ") and re.search(r"@" + re.escape(fn) + r"\(", l2):
                    lines[j] = re.sub(r"^define (internal|private) ", "define ", l2)
        lines[i] = ""

    # ---- hooked file-local functions: global, so the link's --wrap reaches them
    hooks = hooked_elf()
    for j, l2 in enumerate(lines):
        if l2.startswith("define internal "):
            m = re.search(r"@(" + NAME + r")\(", l2)
            if m and m.group(1).strip('"') in hooks:
                lines[j] = l2.replace("define internal ", "define ", 1)
                out_map.append(f"{module or '-'} 00000000 hook - - {m.group(1)}")

    text = "\n".join(lines)
    for pat, new in renames:
        text = pat.sub(new, text)
    if decls:
        # after the last line of the header (the first definition or declaration will do)
        idx = text.find("\n@")
        if idx < 0:
            idx = text.find("\ndefine ")
        text = text[:idx + 1] + "\n".join(decls) + "\n" + text[idx + 1:]
    Path(a.out).write_text(text, encoding="utf-8", errors="surrogateescape", newline="\n")
    Path(a.out + ".map").write_text("".join(l + "\n" for l in out_map), newline="\n")


if __name__ == "__main__":
    main()
