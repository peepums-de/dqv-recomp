#!/usr/bin/env python3
"""Puts every ARM `asm` function body of the given files under
`#ifndef DQ5_PC` (the PC build has a C version in pc/, docs/PC.md).
Bodies already in the `#else` of an `#ifdef NONMATCHING` are left alone
(the PC build defines NONMATCHING). mwcc never defines DQ5_PC, so the
matching build is unchanged. Keeps each file's line endings.

    python tools/pc_wrap_asm.py FILE...      (prints what it wrapped)
"""
import re
import sys

START = re.compile(r"^(static\s+|inline\s+|extern\s+\"C\"\s+)*(ARM\s+|THUMB\s+)?asm\s+[A-Za-z_][^;]*\(")


def wrap(path):
    raw = open(path, "rb").read()
    eol = b"\r\n" if b"\r\n" in raw else b"\n"
    lines = raw.decode("latin-1").split(eol.decode())
    out, i, n, wrapped = [], 0, len(lines), []
    stack = []  # preprocessor: (kind, mentions NONMATCHING, in else)
    while i < n:
        line = lines[i]
        s = line.strip()
        if s.startswith("#if"):
            stack.append(["if", "NONMATCHING" in s or "DQ5_PC" in s, False])
        elif s.startswith("#else") and stack:
            stack[-1][2] = True
        elif s.startswith("#endif") and stack:
            stack.pop()
        guarded = any(k[1] for k in stack)
        if START.match(line) and not guarded:
            j = i
            while j < n and lines[j].rstrip() != "}":
                j += 1
            if j == n:
                raise SystemExit(f"{path}:{i + 1}: no closing brace")
            # a comment line just above stays with the function
            out.append("#ifndef DQ5_PC  // ARM assembly: the PC build's version is in pc/")
            out.extend(lines[i:j + 1])
            out.append("#endif")
            wrapped.append(line.strip())
            i = j + 1
            continue
        out.append(line)
        i += 1
    if wrapped:
        open(path, "wb").write(eol.join(o.encode("latin-1") for o in out))
    return wrapped


if __name__ == "__main__":
    for p in sys.argv[1:]:
        for w in wrap(p):
            print(f"{p}: {w}")
