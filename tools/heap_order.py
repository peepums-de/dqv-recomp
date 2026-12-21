"""Find a definition order of statics that mwcc lays out in a wanted order
(docs/DECOMP.md, "Statics order").

mwcc sorts a file's data objects by size with a heapsort (unstable), run on
the definitions in reverse order (checked on SaveLoad and TextAPI). Objects
of other sections take part in the sort too; give them with section=other
and they are left out of the wanted order.

    python tools/heap_order.py [--forward] 'name:size[:other]' ... -- want1 want2 ...

--forward: the sort runs on the definitions in order (seen in the NitroSDK C files
built with sp1p2, pm.c).

Prints a definition order (first defined first).
"""
import random
import sys

sys.setrecursionlimit(10000)


def heapsort(items, key):
    a = list(items)
    n = len(a)

    def sift(start, end):
        root = start
        while 2 * root + 1 <= end:
            child = 2 * root + 1
            if child + 1 <= end and key(a[child]) < key(a[child + 1]):
                child += 1
            if key(a[root]) < key(a[child]):
                a[root], a[child] = a[child], a[root]
                root = child
            else:
                return
    for start in range((n - 2) // 2, -1, -1):
        sift(start, n - 1)
    for end in range(n - 1, 0, -1):
        a[0], a[end] = a[end], a[0]
        sift(0, end - 1)
    return a


FORWARD = '--forward' in sys.argv
if FORWARD:
    sys.argv.remove('--forward')


def layout(defs, size):
    return heapsort(defs if FORWARD else defs[::-1], lambda x: size[x])


def main():
    i = sys.argv.index('--')
    size, other = {}, set()
    for a in sys.argv[1:i]:
        p = a.split(':')
        size[p[0]] = int(p[1], 0)
        if len(p) > 2:
            other.add(p[0])
    want = sys.argv[i + 1:]
    names = list(size)

    def score(defs):
        out = [x for x in layout(defs, size) if x not in other]
        return sum(1 for a, b in zip(out, want) if a == b)

    best = None
    rnd = random.Random(1)
    for restart in range(2000):
        cur = names[:]
        rnd.shuffle(cur)
        s = score(cur)
        for step in range(3000):
            a, b = rnd.randrange(len(cur)), rnd.randrange(len(cur))
            cur[a], cur[b] = cur[b], cur[a]
            t = score(cur)
            if t >= s:
                s = t
            else:
                cur[a], cur[b] = cur[b], cur[a]
            if s == len(want):
                print('FOUND', cur)
                print('layout', layout(cur, size))
                return
        if best is None or s > best[0]:
            best = (s, cur[:])
    print('best', best)


main()
