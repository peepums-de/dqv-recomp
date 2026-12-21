"""Byte comparison of one compiled function with DQV's, for functions whose
literal pools sit mid-function (the disassembly stops there): the
halfwords that differ, relocated words (calls, pool addresses) skipped.

    python tools/bdiff.py OBJ SYMBOL DQV_ADDR      (overlay: DQ_MODULE=ov001)
"""
import sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

import module
import wip

obj, sym, addr = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
rom = module.ROM.read_bytes()
with open(obj, "rb") as f:
    elf = ELFFile(f)
    s = next(x for x in elf.get_section_by_name(".symtab").iter_symbols() if x.name == sym)
    sec = elf.get_section(s["st_shndx"])
    start, size = s["st_value"], s["st_size"]
    ours = sec.data()[start:start + size]
    skip = set()
    for rs in elf.iter_sections():
        if isinstance(rs, RelocationSection) and elf.get_section(rs["sh_info"]).name == sec.name \
                and elf.get_section(rs["sh_info"]) is not None and rs["sh_info"] == s["st_shndx"]:
            for r in rs.iter_relocations():
                o = r["r_offset"] - start
                if 0 <= o < size:
                    skip.update(range(o, o + 4))
theirs = rom[addr - module.BASE:addr - module.BASE + size]
diffs = [o for o in range(0, size, 2) if o not in skip and ours[o:o + 2] != theirs[o:o + 2]]
print("%s: %d bytes, %d halfwords differ" % (sym, size, len(diffs)))
wip.record("bdiff", obj=obj, name=sym, addr=addr, size=size, differ=len(diffs))
for o in diffs[:40]:
    print("  +0x%03x  ours %s  dqv %s" % (o, ours[o:o + 2][::-1].hex(), theirs[o:o + 2][::-1].hex()))
