"""Recompute least relation from edge lists, check layer + end conditions, write automaton."""
import os, sys
from itertools import product, permutations
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
from count import counts

def closure(n, edges):
    pairs = sorted(edges)
    table = counts([sorted(edges[p]) for p in pairs])
    arcs = {}
    bad = set()
    m = len(pairs)
    for i, j, k in product(range(m), repeat=3):
        c = table[i, j][k]
        if not c: continue
        src, dst = zip(pairs[i], pairs[j], pairs[k])
        arcs.setdefault(src, set()).add(dst)
        if len(set(dst)) == 1 and not (i == j == k and c == len(edges[pairs[i]])):
            bad.add(src)
    starts = {t for t in product((0, 1), repeat=3) if sum(t) != 2}
    seen = set(starts); stack = list(seen)
    while stack:
        for u in arcs.get(stack.pop(), ()):
            if u not in seen:
                seen.add(u); stack.append(u)
    ok = not (seen & bad) and (0, 1, 1) not in seen
    return seen, ok, seen & bad

def write(path, n, rel, edges):
    out = [str(n), str(len(rel))] + ['%d %d %d' % t for t in sorted(rel)]
    es = sorted(e for e in edges if edges[e])
    out.append(str(len(es)))
    for e in es:
        ws = sorted(edges[e]); out.append(' '.join(map(str, (e[0], e[1], len(ws), *ws))))
    open(path, 'w').write('\n'.join(out) + '\n')

def read(path):
    it = iter(map(int, open(path).read().split()))
    n = next(it); r = next(it)
    for _ in range(3*r): next(it)
    E = {}
    for _ in range(next(it)):
        i, j, c = next(it), next(it), next(it)
        E[i, j] = {next(it) for _ in range(c)}
    return n, E
