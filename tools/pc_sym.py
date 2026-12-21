#!/usr/bin/env python3
"""Names for addresses in the PC exe, from its link map (out/pc/dqv.map):
python tools/pc_sym.py ADDR..."""
import bisect
import os
import re
import subprocess
import sys

syms = []
MAP = "out/%s/dqv.map" % os.environ.get("DQV_PC_BUILD", "pc")  # (DQV_PC_BUILD: another build)
for line in open(MAP, encoding="latin-1"):
    m = re.match(r"\s*([0-9a-f]{8})\s+([0-9a-f]{8})\s+([0-9a-f]+)\s+(\S.*)$", line)
    if m and not m.group(4).startswith((".", "<", "/")) and ":(" not in m.group(4):
        syms.append((int(m.group(1), 16), int(m.group(2), 16), m.group(4).strip()))
syms.sort()
keys = [s[0] for s in syms]
names = []
for a in sys.argv[1:]:
    v = int(a, 16)
    if v >= 0x10000000:
        v -= 0x10000000  # the map gives RVAs (image base 0x10000000)
    i = bisect.bisect_right(keys, v) - 1
    names.append((a, syms[i][2] if i >= 0 else "?", v - syms[i][0] if i >= 0 else 0))
dm = subprocess.run(["llvm-cxxfilt", "-_"], input="\n".join(n for _, n, _ in names), capture_output=True, text=True).stdout.split("\n")
for (a, n, off), d in zip(names, dm):
    print(f"{a} {d}+{off:#x}")
