#!/usr/bin/env python3
"""Compiles one file the way the PC build does (tools/configure_pc.py),
for checking it alone: python tools/pc_check.py FILE [-S] (no output file
unless -S: then FILE's x86 assembly on stdout)."""
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import configure_pc as c  # noqa: E402

f = sys.argv[1].replace(chr(92), "/")
host = f.startswith("pc/host")
cxx = f.endswith(".cpp") or f in c.CXX_FROM_C
if host:
    flags = ["clang++"] + c.COMMON + c.HOST_CXX + c.HOST_INC
else:
    flags = (["clang++"] if cxx else ["clang"]) + c.COMMON + c.GAME_ARCH + (c.GAME_CXX if cxx else c.GAME_C) + c.GAME_DEFS + c.includes()
if "-S" in sys.argv[2:]:
    flags += ["-S", "-o", "-"]
else:
    flags += ["-fsyntax-only"]
r = subprocess.run(flags + [f])
sys.exit(r.returncode)
