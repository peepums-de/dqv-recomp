"""Instruction diff of one function: ours (compiled) against DQV's (the gap asm).

    python tools/idiff.py OBJ SYMBOL DQV_ADDR

Branch targets, pool loads and call names are reduced to their kind, so
what differs is the code itself. (Overlay: DQ_MODULE=ov001.)
"""
import difflib
import re
import subprocess
import sys
from pathlib import Path

import module

obj, sym, addr = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)


def norm(op):
    op = op.strip().lower()
    op = re.sub(r"\s+", " ", op)
    op = re.sub(r"^(b[a-z]*|bl|blx) (0x[0-9a-f]+|\.l_[0-9a-f]+|[a-z_][\w.]*)( .*)?$", r"\1 X", op)
    op = re.sub(r"\[pc, #0x[0-9a-f]+\]", "[pc]", op)
    op = re.sub(r"^ldr (r\d+), \.l_[0-9a-f]+$", r"ldr \1, [pc]", op)
    op = op.replace(", #0x0]", "]")
    op = re.sub(r"^blx? X$", "bl X", op)
    # Thumb's two-operand forms as the three-operand ones dsd writes
    op = re.sub(r"^(ands|orrs|eors|bics|adcs|sbcs|muls|lsls|lsrs|asrs|rors) (r\d+), (r\d+)$", r"\1 \2, \2, \3", op)
    op = re.sub(r"^(add|sub) sp, #", r"\1 sp, sp, #", op)
    return op


out = subprocess.run(["llvm-objdump", "-d", "--no-show-raw-insn", "--triple=thumbv5te",
                      "--disassemble-symbols=" + sym, obj], capture_output=True, text=True).stdout
ours = []
for line in out.splitlines():
    m = re.match(r"\s+[0-9a-f]+:\s+(\S.*)$", line)
    if m:
        ours.append(norm(m.group(1).split("@")[0]))
tag = "@main_" if module.OVERLAY is None else "@ov%03d_" % module.OVERLAY
theirs = []
for path in sorted(p for p in Path("build/eur/asm").glob("*.s") if tag in p.name):
    text = path.read_text()
    a = text.find(": ; 0x%08x\n" % addr)
    if a < 0:
        continue
    for line in text[a:text.index("_func_end", a)].splitlines()[1:]:
        line = line.strip()
        if not line or line.endswith(":") or line.startswith((".", "thumb", "arm")):
            continue
        theirs.append(norm(line))
    break
# literal pools in ours show as instructions after the last return: cut at the same length
for tag_, a, b in [("ours", len(ours), 0), ("dqv", len(theirs), 0)]:
    pass
w = 38
sm = difflib.SequenceMatcher(None, ours, theirs, autojunk=False)
for op, i1, i2, j1, j2 in sm.get_opcodes():
    if op == "equal":
        for k in range(i2 - i1):
            print("  %-*s  %s" % (w, ours[i1 + k], theirs[j1 + k]))
    else:
        n = max(i2 - i1, j2 - j1)
        for k in range(n):
            a = ours[i1 + k] if i1 + k < i2 else ""
            b = theirs[j1 + k] if j1 + k < j2 else ""
            print("! %-*s  %s" % (w, a, b))
