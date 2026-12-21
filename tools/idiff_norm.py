"""idiff's instruction normalisation (shared with fmatch.py)."""
import re


def norm(op):
    op = op.strip().lower()
    op = re.sub(r"\s+", " ", op)
    # llvm-objdump prints ARM immediates in decimal, dsd in hex
    op = re.sub(r"#(-?)(\d+)(?![\dx])", lambda m: "#%s0x%x" % (m.group(1), int(m.group(2))), op)
    op = re.sub(r"^(b[a-z]*|bl|blx) (0x[0-9a-f]+|\.l_[0-9a-f]+|[a-z_][\w.]*)( .*)?$", r"\1 X", op)
    op = re.sub(r"\[pc, #0x[0-9a-f]+\]", "[pc]", op)
    op = re.sub(r"^ldr (r\d+), \.l_[0-9a-f]+$", r"ldr \1, [pc]", op)
    op = op.replace(", #0x0]", "]")
    op = re.sub(r"^blx? X$", "bl X", op)
    # Thumb's two-operand forms as the three-operand ones dsd writes
    op = re.sub(r"^(ands|orrs|eors|bics|adcs|sbcs|muls|lsls|lsrs|asrs|rors) (r\d+), (r\d+)$", r"\1 \2, \2, \3", op)
    op = re.sub(r"^(add|sub) sp, #", r"\1 sp, sp, #", op)
    return op
