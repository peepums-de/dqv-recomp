"""Pairs DQV's functions in a range with a compiled file's functions by
likeness (normalised instructions), not by order: for a file DQV reordered.

    python tools/fmatch.py OBJ START END [-a]

Prints, for each DQV function, the most alike of ours with the ratio
(1.00: the same instructions). -a lists every pair above 0.5.
(Overlay: DQ_MODULE=ov001.)
"""
import difflib
import re
import subprocess
import sys
from pathlib import Path

import module
from idiff_norm import norm

obj, start, end = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
show_all = "-a" in sys.argv

dqv = []
for line in open(module.SYMBOLS):
    m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
    if m and start <= int(m.group(4), 16) < end:
        dqv.append((int(m.group(4), 16), m.group(1)))
dqv.sort()

# ours: every function of the object
out = subprocess.run(["llvm-objdump", "-d", "--no-show-raw-insn", "--triple=thumbv5te", obj],
                     capture_output=True, text=True).stdout
ours, cur = {}, None
for line in out.splitlines():
    m = re.match(r"^[0-9a-f]+ <(.+)>:$", line)
    if m:
        cur = m.group(1)
        ours[cur] = []
        continue
    m = re.match(r"\s+[0-9a-f]+:\s+(\S.*)$", line)
    if m and cur and not cur.startswith("$"):
        ours[cur].append(norm(m.group(1).split("@")[0]))

# DQV's: from the gap asm
tag = "@main_" if module.OVERLAY is None else "@ov%03d_" % module.OVERLAY
texts = [p.read_text() for p in sorted(Path("build/eur/asm").glob("*.s")) if tag in p.name]
theirs = {}
for addr, name in dqv:
    for text in texts:
        a = text.find(": ; 0x%08x\n" % addr)
        if a < 0:
            continue
        body = []
        for line in text[a:text.index("_func_end", a)].splitlines()[1:]:
            line = line.strip()
            if not line or line.endswith(":") or line.startswith((".", "thumb", "arm")):
                continue
            body.append(norm(line))
        theirs[addr] = body
        break


def ratio(a, b):
    # ours carry their literal pools as instructions at the end: compare as long as DQV's
    a = a[: len(b) + 2]
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


for addr, name in dqv:
    b = theirs.get(addr, [])
    scored = sorted(((ratio(v, b), k) for k, v in ours.items() if v), reverse=True)
    if show_all:
        print("%08x %4d %s" % (addr, len(b), name))
        for r, k in scored:
            if r < 0.5:
                break
            print("        %.2f %s" % (r, k))
    else:
        r, k = scored[0] if scored else (0, "-")
        print("%08x %4d %.2f %-50s %s" % (addr, len(b), r, k, name))
