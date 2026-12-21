"""Removes the temporary delinks entry setup_tu.sh added for SRC (instead of git checkout).
    python tools/untu.py SRC"""
import sys
sys.path.insert(0, 'tools')
import module
src = sys.argv[1]
p = module.DELINKS
b = open(p, 'rb').read()
nl = b'\r\n' if b'\r\n' in b else b'\n'
lines = b.split(nl)
out, skip = [], False
for i, l in enumerate(lines):
    if l == src.encode() + b':':
        skip = True
        if out and out[-1] == b'':
            out.pop()
        continue
    if skip:
        if l.startswith(b' ') or l.startswith(b'\t'):
            continue
        skip = False
    out.append(l)
open(p, 'wb').write(nl.join(out))
print('removed', src)
