"""Per-function comparison of a compiled file with DQV's original code.

    python tools/fdiff.py build/eur/src/main/menu/X.o 0x0201c8a8

Prints each function as same/DIFF (relocated places aside) and, for a
DIFF, the first differing offsets with both bytes, to go with the
disassembly in build/eur/asm.
"""
import sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

from textmap import text_layout

import module

ROM = module.ROM.read_bytes()
BASE = module.BASE
obj, start = sys.argv[1], int(sys.argv[2], 16)
with open(obj, "rb") as f:
    elf = ELFFile(f)
    secs = list(elf.iter_sections())
    symtab = elf.get_section_by_name(".symtab")
    where, _ = text_layout(elf, start)
    for i, pos in where.items():
        sec = secs[i]
        data = bytearray(sec.data())
        orig = bytearray(ROM[pos - BASE:pos - BASE + len(data)])
        for rs in secs:
            if isinstance(rs, RelocationSection) and rs["sh_info"] == i:
                for r in rs.iter_relocations():
                    o = r["r_offset"]
                    data[o:o + 4] = orig[o:o + 4] = bytes(4)
        name = next((s.name for s in symtab.iter_symbols()
                     if s["st_shndx"] == i and s["st_info"]["type"] == "STT_FUNC" and not s.name.startswith("$")), "?")
        if data == orig:
            print("same %08x %s" % (pos, name))
        else:
            d = [k for k in range(len(data)) if data[k] != orig[k]]
            print("DIFF %08x %s (%d bytes, %d differ; ours %d long, DQV's next function decides its length)"
                  % (pos, name, len(data), len(d), len(data)))
            for k in d[:6]:
                print("     +%03x ours %02x dqv %02x" % (k, data[k], orig[k]))
