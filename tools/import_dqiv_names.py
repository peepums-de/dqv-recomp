#!/usr/bin/env python3
"""Give DQV functions the names of identical DQIV functions.

A DQV function takes a DQIV name when its code is byte-identical to a DQIV
function (relocated words masked, see compare_dqiv.py), or, for the SDK
libraries (DQIV's libs/), has the same instruction structure (other SDK
version: offsets and constants may differ), and the match is unique both
ways: one distinct DQIV name for that code, one DQV function
with that code, and the name not taken elsewhere. Only symbols.txt names
change; the build output stays the same.

Usage: python tools/import_dqiv_names.py [--dry]
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_dqiv as cmp  # noqa: E402

ROOT = cmp.ROOT
MIN_SIZE = 8


def main():
    dry = "--dry" in sys.argv
    sys.argv = [sys.argv[0], "eur", "eur_thumb"]
    dq4 = cmp.load_dqiv()
    dq5 = cmp.load_dqv_all()

    def skel(mode, b):
        return ("skel", mode, tuple(cmp.skeleton(b, mode)))

    names4 = defaultdict(set)
    for name, src, mode, b in dq4:
        names4[(mode, b)].add(name)
        if src.startswith("libs/") and len(b) >= 16:
            names4[skel(mode, b)].add(name)
    count5 = defaultdict(int)
    for _, _, mode, _, b in dq5:
        count5[(mode, b)] += 1
        count5[skel(mode, b)] += 1

    existing = set()
    cfg = ROOT / "config" / "eur" / "arm9"
    files = [cfg / "symbols.txt", cfg / "itcm" / "symbols.txt", cfg / "dtcm" / "symbols.txt"]
    files += sorted((cfg / "overlays").glob("*/symbols.txt"))
    for f in files:
        for line in f.read_text().splitlines():
            existing.add(line.split(" ", 1)[0])

    rename = {}  # (module, addr) -> new name
    taken = defaultdict(int)
    for name, mod, mode, addr, b in dq5:
        new = None
        for key in ((mode, b), skel(mode, b)):
            cand = names4.get(key)
            if len(b) >= MIN_SIZE and cand and len(cand) == 1 and count5[key] == 1:
                new = next(iter(cand))
                break
        if new is None:
            continue
        if not re.match(r"^func_", name) or new.startswith("func_"):
            continue
        rename[(mod, addr)] = new
        taken[new] += 1
    rename = {k: v for k, v in rename.items() if taken[v] == 1 and v not in existing}

    module_of = {cfg / "symbols.txt": "main", cfg / "itcm" / "symbols.txt": "itcm",
                 cfg / "dtcm" / "symbols.txt": "dtcm"}
    for f in files:
        mod = module_of.get(f, f.parent.name)
        lines = f.read_text().splitlines()
        changed = 0
        for i, line in enumerate(lines):
            m = re.match(r"^(\S+) (kind:function.* addr:0x([0-9a-f]+).*)$", line)
            if m and (mod, int(m[3], 16)) in rename:
                lines[i] = f"{rename[(mod, int(m[3], 16))]} {m[2]}"
                changed += 1
        if changed and not dry:
            f.write_text("\n".join(lines) + "\n")
        if changed:
            print(f"{f.relative_to(ROOT)}: {changed} names")
    print(f"total: {len(rename)} names")


if __name__ == "__main__":
    main()
