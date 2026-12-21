"""Config YAML of the modded build: config/eur/arm9/config.yaml with its
build output in build/eur_mod and every other path pointing where it did.

    python tools/mod_config.py VERSION OUT_YAML
"""
import os
import re
import sys

version, out = sys.argv[1], sys.argv[2]
src_dir = os.path.join("config", version, "arm9")
src = os.path.join(src_dir, "config.yaml")
out_dir = os.path.dirname(out)
build = os.path.join("build", version)
build_mod = os.path.join("build", version + "_mod")


def move(path):
    """A path relative to the original YAML, relative to the new one."""
    full = os.path.normpath(os.path.join(src_dir, path))
    # the build's outputs go to the modded build's folder (its delinked
    # objects are the matching build's)
    if (full == build or full.startswith(build + os.sep)) and not full.startswith(os.path.join(build, "delinks")):
        full = build_mod + full[len(build):]
    return os.path.relpath(full, out_dir).replace(os.sep, "/")


lines = []
for line in open(src, encoding="utf-8").read().splitlines():
    m = re.match(r"(\s*(?:- )?)(rom_config|build_path|delinks_path|object|delinks|symbols|relocations): (\S+)$", line)
    if m:
        line = "%s%s: %s" % (m.group(1), m.group(2), move(m.group(3)))
    lines.append(line)
os.makedirs(out_dir, exist_ok=True)
open(out, "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
