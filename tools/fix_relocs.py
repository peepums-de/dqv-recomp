"""Rewrites references into a decompiled file's object as base + offset.

Code elsewhere may point at a member inside a global (g_MenuDisplays.face_
at g_MenuDisplays + 0x1034, a vtable + 8); dsd recorded those against an
address symbol that no longer exists once the file is C++. This rewrites
every relocation in config/eur/arm9/relocs.txt and the overlays' whose
target in the main ARM9 falls inside [start, end) but after start as
"to:<nearest named symbol at or below> add:<offset>".

    python tools/fix_relocs.py 0x02114dd4 0x0211b148
"""
import re
import sys
from pathlib import Path

import module

start, end = int(sys.argv[1], 16), int(sys.argv[2], 16)
# the file's named globals inside the range: a reference goes to the nearest
# one at or below its target (a static's address has no symbol to resolve)
bases = [start]
for line in module.SYMBOLS.read_text().splitlines():
    m = re.match(r"(\S+) kind:\S+.*addr:0x([0-9a-f]+)", line)
    a = int(m.group(2), 16) if m else 0
    # a placeholder name is the symbol's own address (data_ov001_... in an
    # overlay); data_021098c4 elsewhere is a real (DQIV) name
    if m and not re.match(r"(data|func)_(ov\d+_)?%08x$" % a, m.group(1)) and start < a < end:
        bases.append(a)
bases.sort()
# the module, or a list of overlays sharing the address that names it
if module.OVERLAY is None:
    target = re.escape(module.RELOC_MODULE)
else:
    target = r"(?:overlay\(%d\)|overlays\((?:\d+,)*%d(?:,\d+)*\))" % (module.OVERLAY, module.OVERLAY)
pattern = re.compile(r"(from:0x[0-9a-f]+ kind:\S+ )to:0x([0-9a-f]+)(?: add:(-?0x[0-9a-f]+))?( module:" + target + r".*)")
files = [Path("config/eur/arm9/relocs.txt")] + sorted(Path("config/eur/arm9/overlays").glob("*/relocs.txt"))
total = 0
for relocs in files:
    out, n = [], 0
    for line in relocs.read_text().splitlines():
        m = pattern.match(line)
        if m:
            to = int(m.group(2), 16)
            add = int(m.group(3), 16) if m.group(3) else 0
            if start < to < end and to not in bases:
                base = max(b for b in bases if b <= to)
                line = "%sto:0x%08x add:0x%x%s" % (m.group(1), base, to - base + add, m.group(4))
                n += 1
        out.append(line)
    if n:  # each file keeps its own line endings
        nl = "\r\n" if b"\r\n" in relocs.read_bytes() else "\n"
        relocs.write_text("\n".join(out) + "\n", newline=nl)
    total += n
print(total, "rewritten")
