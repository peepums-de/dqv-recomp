"""Names DQV's functions after a compiled file's vtable.

A vtable our file emits points at functions of other classes (a base
class's virtuals) that DQV may know only as placeholders. Each slot of our
vtable is paired with the same slot of DQV's (DQV_VPTR: the address the
constructor stores, the first function's slot), and a placeholder there
takes our name.

    DQ_MODULE=ov001 python tools/vtable_names.py OBJ _ZTV17TownCharacterDraw DQV_VPTR [--dry]
"""
import re
import struct
import sys

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

import module

obj, vtname, vptr = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
dry = "--dry" in sys.argv
HEADER = 8  # mwcc: two words before the first function's slot

with open(obj, "rb") as f:
    elf = ELFFile(f)
    symtab = elf.get_section_by_name(".symtab")
    vt = next(s for s in symtab.iter_symbols() if s.name == vtname)
    sec_index = vt["st_shndx"]
    slots = {}
    for rs in elf.iter_sections():
        if isinstance(rs, RelocationSection) and rs["sh_info"] == sec_index:
            for r in rs.iter_relocations():
                off = r["r_offset"] - vt["st_value"]
                if HEADER <= off < vt["st_size"]:
                    slots[off - HEADER] = symtab.get_symbol(r["r_info_sym"]).name

rom = module.ROM.read_bytes()
want = {}
for slot, name in sorted(slots.items()):
    target = struct.unpack_from("<I", rom, vptr + slot - module.BASE)[0] & ~1
    want[target] = name

placeholder = re.compile(r"func_(ov\d+_)?([0-9a-f]{8})$")
renamed = 0
for path in module.symbol_files():
    raw = path.read_bytes()
    nl = b"\r\n" if b"\r\n" in raw else b"\n"
    lines = raw.split(nl)
    for k, line in enumerate(lines):
        m = re.match(rb"(\S+)( kind:function.*addr:0x([0-9a-f]+).*)$", line)
        if not m:
            continue
        addr = int(m.group(3), 16)
        name = m.group(1).decode()
        if addr in want and want[addr] != name:
            if placeholder.match(name):
                print("%08x %s -> %s" % (addr, name, want[addr]))
                lines[k] = want[addr].encode() + m.group(2)
                renamed += 1
            else:
                print("%08x %s (ours: %s) left" % (addr, name, want[addr]))
    if not dry:
        path.write_bytes(nl.join(lines))
print(renamed, "renamed")
