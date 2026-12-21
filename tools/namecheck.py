"""Our object's functions (textmap layout) against the module's symbols.

Names imported from DQIV by similarity can be wrong; when such a name is
one of ours at another address, port_tu's renaming leaves it and calls
resolve to the wrong function (the ROM differs). This lists every function
whose DQV symbol has another name, or whose name is also elsewhere.

    DQ_MODULE=ov001 python tools/namecheck.py OBJ START
"""
import re, sys
from elftools.elf.elffile import ELFFile
sys.path.insert(0, 'tools')
import module
from textmap import text_layout
obj, start = sys.argv[1], int(sys.argv[2], 16)
syms = {}
byname = {}
for line in open(module.SYMBOLS):
    m = re.match(r"(\S+) kind:function.*addr:0x([0-9a-f]+)", line)
    if m:
        syms[int(m.group(2), 16)] = m.group(1)
        byname.setdefault(m.group(1), []).append(int(m.group(2), 16))
with open(obj, 'rb') as f:
    elf = ELFFile(f)
    where, _ = text_layout(elf, start)
    for s in elf.get_section_by_name('.symtab').iter_symbols():
        if s["st_info"]["type"] == "STT_FUNC" and not s.name.startswith("$") and s['st_shndx'] in where:
            a = where[s['st_shndx']]
            cur = syms.get(a)
            others = [hex(x) for x in byname.get(s.name, []) if x != a]
            if cur != s.name or others:
                print('%08x ours %s | symbols %s | name also at %s' % (a, s.name, cur, others))
