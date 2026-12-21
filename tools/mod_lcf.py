"""Linker script of the modded build: the matching build's, with each modded
source's sections padded to the original file's size (from the delinks
files), so a modded file smaller than the original never moves what comes
after it (the runtime reads the game's data and code at their original
addresses). The modded sections' sizes come from a first link without the
padding (its map: what the linker kept). A modded section larger than the
original cannot be padded: it is left as it is and named here (what follows
it in its module moves).

    python tools/mod_lcf.py LCF_IN FIRST_LINK_MAP LCF_OUT SOURCE=OBJECT...
"""
import glob
import re
import sys
from pathlib import Path

lcf_in, map_path, lcf_out, pairs = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]

# each source's original section sizes, over every module's delinks
ranges = {}
for path in glob.glob("config/eur/arm9/**/delinks.txt", recursive=True):
    cur = None
    for line in open(path, encoding="utf-8"):
        m = re.match(r"(src/\S+):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s*(\.\w+)\s+start:0x([0-9a-f]+)\s+end:0x([0-9a-f]+)", line)
        if m and cur:
            ranges.setdefault(cur, {})[m.group(1)] = int(m.group(3), 16) - int(m.group(2), 16)

# the first link's spans: object -> section -> [lowest address, end]
spans = {}
for line in open(map_path, encoding="utf-8", errors="ignore"):
    m = re.match(r"\s+([0-9A-F]{8}) ([0-9A-F]{8}) (\.\w+)\s.*\((\S+\.o)\)\s*$", line)
    if not m:
        continue
    a, size, sec, obj = int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4)
    s = spans.setdefault(obj, {}).setdefault(sec, [a, a])
    s[0], s[1] = min(s[0], a), max(s[1], a + size)

pads = {}  # object file name -> {section: original size}
for pair in pairs:
    src, obj = pair.split("=", 1)
    src, name = Path(src).as_posix(), Path(obj).name
    if src not in ranges:
        sys.exit("mod_lcf: %s is not in a delinks file (its original size is not known)" % src)
    keep = {}
    for sec, size in ranges[src].items():
        span = spans.get(name, {}).get(sec)
        have = span[1] - span[0] if span else 0
        if have <= size:
            keep[sec] = size
        else:
            print("mod_lcf: %s %s is 0x%x, the original 0x%x: not padded (what follows it in its module moves)"
                  % (src, sec, have, size))
    pads[name] = keep

out = []
for line in open(lcf_in, encoding="utf-8").read().splitlines():
    m = re.match(r"(\s*)(\S+\.o)\((\.\w+)\)\s*$", line)
    if m and m.group(2) in pads and m.group(3) in pads[m.group(2)]:
        ind, obj, sec = m.groups()
        sym = "__mod_%s_%s" % (re.sub(r"\W", "_", obj), sec[1:])
        out.append("%s%s = .;" % (ind, sym))
        out.append(line)
        out.append("%s. = %s + 0x%x;" % (ind, sym, pads[obj][sec]))  # the original size
        continue
    out.append(line)
open(lcf_out, "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
