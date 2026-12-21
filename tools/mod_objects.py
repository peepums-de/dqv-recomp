"""The modded build's object list: the matching build's, with the objects
of the sources that have DQ5_MOD parts replaced by their modded builds.

    python tools/mod_objects.py OBJECTS_TXT OUT MOD_OBJECT...
"""
import os
import sys

src, out, mods = sys.argv[1], sys.argv[2], sys.argv[3:]
by_name = {os.path.basename(m): m for m in mods}
lines = []
for line in open(src, encoding="utf-8").read().splitlines():
    path = line.strip().strip('"')
    if os.path.basename(path) in by_name and path.replace("\\", "/").startswith("build/") and "_dsd_gap" not in path:
        line = '"%s"' % by_name[os.path.basename(path)].replace("/", "\\")
    lines.append(line)
open(out, "w", encoding="utf-8").write("\n".join(lines) + "\n")
# the linker writes the modules' binaries to build/ beside its output
os.makedirs(os.path.join(os.path.dirname(out), "build"), exist_ok=True)
os.makedirs(os.path.join(os.path.dirname(out), "pre", "build"), exist_ok=True)  # (the first link, unpadded: mod_lcf.py)
