"""Inverse of mwcc's data-object sort (tools/object_order.py: the creation list is reversed and
heapsorted by size, Floyd build-heap then repeated swap-and-sift, strict comparisons).

Given the sorted output (a list of labels with sizes), enumerate every input array that the heapsort
maps to it. The forward sort is a fixed sequence of sifts; each sift moves the root value down one
path and is undone by choosing the node where that value landed, lifting the path back, and checking
with the forward sift. Equal keys never swap, so most steps have one or two candidates; the
enumeration is a depth-first search over them.

    from inverse_order import preimages
    for inp in preimages(output_labels, size):   # inp: the array before sorting = reversed creation order
        creation = inp[::-1]

Labels that are interchangeable (unnamed vtables of one size, unknown dead objects) should share one
label, so equivalent arrays collapse. `limit` stops after that many results.
"""
import sys


def sift(a, start, end, key):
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


def heapsort(items, key):
    a = list(items)
    n = len(a)
    for start in range((n - 2) // 2, -1, -1):
        sift(a, start, n - 1, key)
    for end in range(n - 1, 0, -1):
        a[0], a[end] = a[end], a[0]
        sift(a, 0, end - 1, key)
    return a


def steps(n):
    """The forward sort as a list of ('sift', start, end) and ('swap', end) operations."""
    ops = []
    for start in range((n - 2) // 2, -1, -1):
        ops.append(('sift', start, n - 1))
    for end in range(n - 1, 0, -1):
        ops.append(('swap', end))
        ops.append(('sift', 0, end - 1))
    return ops


def undo_sift(a, start, end, key):
    """Every array b with sift(b, start, end) == a. The sifted value landed at some node p reachable
    from start; the values on the path moved up one step each."""
    n = len(a)
    # candidate landing nodes: every node in the subtree of start within [start, end]
    stack = [start]
    while stack:
        p = stack.pop()
        if p > end:
            continue
        # path from start to p
        path = []
        x = p
        while x != start:
            path.append(x)
            x = (x - 1) // 2
            if x < start:
                break
        if x != start:
            continue
        path.append(start)
        path.reverse()            # start ... p
        b = list(a)
        b[start] = a[p]
        for i in range(len(path) - 1):
            b[path[i + 1]] = a[path[i]]
        c = list(b)
        sift(c, start, end, key)
        if c == a:
            yield b
        stack.append(2 * p + 1)
        stack.append(2 * p + 2)


def is_heap(a, lo, end, key):
    """Max-heap property for every node in [lo, end] whose children are within [.., end]."""
    for i in range(lo, end + 1):
        c = 2 * i + 1
        if c <= end and key(a[i]) < key(a[c]):
            return False
        if c + 1 <= end and key(a[i]) < key(a[c + 1]):
            return False
    return True


def preimages(output, size, limit=None, must=None):
    """Enumerate the inputs whose heapsort is `output`. `must(inp)` may reject an input (it is called
    on complete inputs only). Dead ends are pruned by the heap property: the array before each
    extraction swap is a max-heap on [0, end], and during the build every node past the current
    start already heads a heap."""
    key = lambda x: size[x]
    n = len(output)
    ops = steps(n)
    count = [0]
    half = (n - 2) // 2

    def rec(a, i):
        if i < 0:
            if must is None or must(a):
                count[0] += 1
                yield list(a)
            return
        op = ops[i]
        if op[0] == 'swap':
            end = op[1]
            b = list(a)
            b[0], b[end] = b[end], b[0]
            if not is_heap(b, 0, end, key):
                return
            yield from rec(b, i - 1)
        else:
            _, start, end = op
            for b in undo_sift(a, start, end, key):
                if start > 0 or end == n - 1:
                    # build phase: before sift(start), the nodes start+1..half head heaps already
                    if not is_heap(b, start + 1, n - 1, key):
                        continue
                yield from rec(b, i - 1)
                if limit is not None and count[0] >= limit:
                    return

    yield from rec(list(output), len(ops) - 1)


if __name__ == '__main__':
    # self test: random inputs must be among their own preimages, and every preimage must sort back
    import random
    rnd = random.Random(1)
    import time
    for trial in range(60):
        n = rnd.randint(1, 9)
        sizes = [rnd.choice([4, 8, 12, 24]) for _ in range(n)]
        labels = ['x%d' % i for i in range(n)]
        size = dict(zip(labels, sizes))
        out = heapsort(labels, lambda x: size[x])
        t = time.time(); pre = list(preimages(out, size, limit=5000))
        assert labels in pre or len(pre) >= 5000, (labels, out, pre[:3])
        for p in pre[:200]:
            assert heapsort(p, lambda x: size[x]) == out
    print('self test ok')
