"""Compares a compiled file with DQV's code function by function, paired
in order (not by position), so one function of another size does not
shift the rest: for hand-decompiling a file DQV changed.

    python tools/fpair.py build/eur/src/main/menu/MessageWindow.o 0x02065b70 0x02066bf0 [-v NAME]

DQV's functions are those of its symbols.txt in [start, end). -v prints
both disassemblies of one function (ours by its name, DQV's paired one).
"""
import re
import subprocess
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from textmap import text_layout

import module
import wip

ROM = module.ROM.read_bytes()
BASE = module.BASE
obj, start, end = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
verbose = sys.argv[sys.argv.index("-v") + 1] if "-v" in sys.argv else None

dqv = []
for line in open(module.SYMBOLS):
    m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", line)
    if m and start <= int(m.group(4), 16) < end:
        dqv.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
dqv.sort()

with open(obj, "rb") as f:
    elf = ELFFile(f)
    secs = list(elf.iter_sections())
    where, _ = text_layout(elf, start)
    symtab = elf.get_section_by_name(".symtab")
    names = {s["st_shndx"]: s.name for s in symtab.iter_symbols()
             if s["st_info"]["type"] == "STT_FUNC" and not s.name.startswith("$")}
    order = sorted(where, key=lambda i: where[i])
    total_same = 0
    rows = []  # for the dashboard (tools/wip.py)
    for k, i in enumerate(order):
        data = bytearray(secs[i].data())
        name = names.get(i, "?")
        if k >= len(dqv):
            print("---- %-50s (DQV has no more functions)" % name)
            continue
        addr, size, dname, mode = dqv[k]
        orig = bytearray(ROM[addr - BASE:addr - BASE + size])
        relocs = []
        for rs in secs:
            if isinstance(rs, RelocationSection) and rs["sh_info"] == i:
                relocs += [r["r_offset"] for r in rs.iter_relocations()]
        n = min(len(data), len(orig))
        for o in relocs:
            data[o:o + 4] = bytes(4)
            if o < len(orig):
                orig[o:o + 4] = bytes(4)
        same = len(data) == len(orig) and data == orig
        total_same += same
        differ = sum(1 for j in range(n) if data[j] != orig[j])
        rows.append([addr, size, int(same), differ, name])
        print("%s %08x %4x/%4x %3d %s" % ("same" if same else "DIFF", addr, len(data), size, differ, name))
        if verbose and verbose in name:
            print(subprocess.run(["llvm-objdump", "-d", "--no-show-raw-insn", "-r", "--triple=thumbv5te",
                                  "--disassemble-symbols=" + name, obj], capture_output=True, text=True).stdout)
            # the module's own gap files (overlays share addresses)
            tag = "@main_" if module.OVERLAY is None else "@ov%03d_" % module.OVERLAY
            for path in sorted(p for p in Path("build/eur/asm").glob("*.s") if tag in p.name):
                text = path.read_text()
                a = text.find(": ; 0x%08x\n" % addr)  # its label, by address (names there may be older)
                if a >= 0:
                    a = text.rfind("\n", 0, a)
                    print(text[a + 1:text.index("_func_end", a)])
                    break
    print("%d of %d the same" % (total_same, len(order)))
    wip.record("fpair", obj=obj, start=start, end=end, funcs=rows,
               dqv_funcs=len(dqv), dqv_bytes=sum(d[1] for d in dqv))
