"""Side-by-side disassembly of one compiled function and DQV's, both through
llvm-objdump (same syntax on both sides), aligned with difflib so a size
difference shows where it is. Relocated words (calls, pool loads) are
compared by mnemonic only.

    python tools/side.py OBJ SYMBOL DQV_ADDR [-t] [-a]   (overlay: DQ_MODULE=ov001)

-t  Thumb (default ARM)
-a  print every line, not only the differing blocks with context
"""
import difflib
import os
import re
import subprocess
import sys
import tempfile

from elftools.elf.elffile import ELFFile

import module

args = [a for a in sys.argv[1:] if not a.startswith("-")]
thumb = "-t" in sys.argv
allrows = "-a" in sys.argv
obj, sym, addr = args[0], args[1], int(args[2], 16)
triple = "thumbv5te" if thumb else "armv5te"

with open(obj, "rb") as f:
    elf = ELFFile(f)
    s = next(x for x in elf.get_section_by_name(".symtab").iter_symbols() if x.name == sym)
    size = s["st_size"]
    secname = elf.get_section(s["st_shndx"]).name

size_t = None
for line in open(module.SYMBOLS if hasattr(module, "SYMBOLS") else "config/eur/arm9/symbols.txt"):
    m = re.search(r"size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
    if m and int(m.group(2), 16) == addr:
        size_t = int(m.group(1), 16)
        break
if size_t is None:
    size_t = size

rom = module.ROM.read_bytes()
theirs = rom[addr - module.BASE:addr - module.BASE + size_t]


def dis_obj():
    out = subprocess.run(["llvm-objdump", "-d", "-r", "--triple=" + triple,
                          "--disassemble-symbols=" + sym, obj],
                         capture_output=True, text=True).stdout
    return parse(out)


def dis_bytes(data):
    d = tempfile.mkdtemp()
    b, o = os.path.join(d, "t.bin"), os.path.join(d, "t.o")
    open(b, "wb").write(data)
    subprocess.run(["llvm-objcopy", "-I", "binary", "-O", "elf32-littlearm",
                    "--rename-section", ".data=.text,code", b, o], check=True)
    out = subprocess.run(["llvm-objdump", "-d", "--triple=" + triple, o],
                         capture_output=True, text=True).stdout
    return parse(out)


def parse(out):
    rows = []
    for line in out.splitlines():
        m = re.match(r"\s+([0-9a-f]+):\s+((?:[0-9a-f]{2,8} ?)+)\s+(\S.*)$", line)
        if m:
            text = m.group(3).split("@")[0].strip()
            rows.append((int(m.group(1), 16), text))
    return rows


def norm(t):
    t = re.sub(r"\s+", " ", t)
    t = re.sub(r"^(b|bl|blx|b[a-z]{2})\s+0x[0-9a-f]+.*", r"\1 X", t)
    t = re.sub(r"\[pc, #-?\d+\]", "[pc]", t)
    return t


ours, them = dis_obj(), dis_bytes(theirs)
a, b = [norm(t) for _, t in ours], [norm(t) for _, t in them]
print("%s  ours 0x%x  dqv 0x%x" % (sym, size, size_t))
sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == "equal":
        if allrows:
            for k in range(i2 - i1):
                print("  %4x %-36s %4x %s" % (ours[i1 + k][0], a[i1 + k], them[j1 + k][0], b[j1 + k]))
        else:
            n = i2 - i1
            for k in list(range(min(2, n))) + (["..."] if n > 4 else []) + list(range(max(2, n - 2), n)):
                if k == "...":
                    print("  ...")
                    continue
                print("  %4x %-36s %4x %s" % (ours[i1 + k][0], a[i1 + k], them[j1 + k][0], b[j1 + k]))
        continue
    la, lb = ours[i1:i2], them[j1:j2]
    for k in range(max(len(la), len(lb))):
        l = "%4x %-36s" % (la[k][0], a[i1 + k]) if k < len(la) else " " * 41
        r = "%4x %s" % (lb[k][0], b[j1 + k]) if k < len(lb) else ""
        print("! %s %s" % (l, r))
