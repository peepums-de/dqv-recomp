"""mwcc sp2p2's order of a file's data objects (.data, .bss, .rodata): predict it
from a creation sequence, or search the sequence that gives a wanted order.
The rules are in docs/DECOMP.md ("Object order, the full model"); in short:

  The compiler creates data objects while it parses and compiles a file.
  With `#pragma ipa file` the list of objects is reversed and heapsorted
  by size (max-heap; the result is ascending), then each section takes its
  objects in that order. Without it, only the objects created before the
  first function are sorted that way; later ones follow in creation order.
  What creates an object, and when:
    - a static or global object: at its declaration (its const-reference
      temporaries just before it, a destructor record just before it);
    - a function-local static with a guard: at the function's declaration:
      guard, destructor record, object;
    - a `static const` scalar (int, float): only when the static
      initializer takes its address, after every declared object, the
      last used first; an `extern const`, a const array, a const struct
      or a class static const: at its declaration;
    - a vtable: last (after everything declared);
    - a function's `const int` locals (.rodata, dropped by -dead): after
      the static initializer's constants, last function first, in order
      inside a function;
    - string literals in code: not sorted, after the sorted objects in
      order of use.

Spec file: one object per line, `name size section` in creation order
(section: data, bss, rodata, or other for an object left out of the
printout). A line `|` marks the first function of a file without
`#pragma ipa file`. `#` starts a comment.

    python tools/object_order.py predict SPEC
    python tools/object_order.py search SPEC --want 'bss: a b c' --want 'data: x y'
        [--before 'a<b' ...] [--group 'a b c' ...] [--limit N]

search keeps the spec's objects but tries every creation order that
satisfies the constraints (`--before 'a<b'`: a created before b; `--group
'a b c'`: these keep their relative order), prints the sequences that give
the wanted section orders. Big sets fall back to random restarts.
"""
import argparse
import itertools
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


def layout(seq, size, sec, first_function=None):
    """Section -> object names, for a creation sequence. first_function: the
    index in seq where the file's first function is (no #pragma ipa file)."""
    if first_function is None:
        out = heapsort(list(seq)[::-1], lambda x: size[x])
    else:
        out = heapsort(list(seq[:first_function])[::-1], lambda x: size[x]) + list(seq[first_function:])
    lay = {}
    for x in out:
        if sec[x] != 'other':
            lay.setdefault(sec[x], []).append(x)
    return lay


def read_spec(path):
    seq, size, sec, first = [], {}, {}, None
    for line in open(path):
        line = line.split('#')[0].strip()
        if not line:
            continue
        if line == '|':
            first = len(seq)
            continue
        name, sz, se = line.split()[:3]
        seq.append(name)
        size[name] = int(sz, 0)
        sec[name] = se
    return seq, size, sec, first


def fmt(lay):
    return ' | '.join('%s: %s' % (s, ' '.join(v)) for s, v in sorted(lay.items()))


def parse_want(wants):
    want = {}
    for w in wants:
        s, names = w.split(':', 1)
        want[s.strip()] = names.split()
    return want


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=['predict', 'search'])
    ap.add_argument('spec')
    ap.add_argument('--want', action='append', default=[], help="'section: name name ...'")
    ap.add_argument('--before', action='append', default=[], help="'a<b'")
    ap.add_argument('--group', action='append', default=[], help="'a b c' keep this relative order")
    ap.add_argument('--limit', type=int, default=20, help='sequences to print')
    ap.add_argument('--tries', type=int, default=200000, help='random tries for big sets')
    args = ap.parse_args()
    seq, size, sec, first = read_spec(args.spec)
    if args.mode == 'predict':
        print(fmt(layout(seq, size, sec, first)))
        return
    want = parse_want(args.want)
    before = []
    for b in args.before:
        a, c = b.split('<')
        before.append((a.strip(), c.strip()))
    for g in args.group:
        names = g.split()
        before += list(zip(names, names[1:]))

    def ok(perm):
        pos = {x: i for i, x in enumerate(perm)}
        return all(pos[a] < pos[b] for a, b in before)

    def fits(perm):
        lay = layout(perm, size, sec, first)
        return all(lay.get(s, []) == names for s, names in want.items())

    found = 0
    n = len(seq)
    if n <= 10:
        for perm in itertools.permutations(seq):
            if ok(perm) and fits(perm):
                found += 1
                if found <= args.limit:
                    print(' '.join(perm))
        print('%d sequences fit' % found)
    else:
        rnd = random.Random(1)
        seen = set()
        for _ in range(args.tries):
            perm = seq[:]
            rnd.shuffle(perm)
            if not ok(perm):
                # repair: sort the constrained names into their required order
                for a, b in before:
                    if perm.index(a) > perm.index(b):
                        perm.remove(a)
                        perm.insert(perm.index(b), a)
                if not ok(perm):
                    continue
            t = tuple(perm)
            if t in seen:
                continue
            seen.add(t)
            if fits(perm):
                found += 1
                if found <= args.limit:
                    print(' '.join(perm))
        print('%d sequences fit (random search, %d distinct tries)' % (found, len(seen)))


if __name__ == '__main__':
    main()
