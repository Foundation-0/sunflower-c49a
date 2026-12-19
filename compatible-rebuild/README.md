# Rebuild without Du and Wright entries

This folder holds an audit. It asks how much of the main bound depends on edge entries adapted from G. Du and Devin Wright.

## What was excluded

The rebuild started from sources with no share-alike condition: Manan Gupta's automaton (CC0) and Will Kirschenman's blocks (MIT). It dropped every entry that also appears in Du's or Wright's data. It then regrew the automaton with the same exchange and insertion search used for the main result.

## Result

The candidate in [cand/](cand/) has 14 states, 99 edges and 6,045 words. It certifies

C49 > 1.571678226425072701

The main result in this repository is 1.571689079515775735. The rebuild is about 1.1e-5 lower. It is still above Gupta's 1.571642688886500504.

Two checks agree on the candidate. Run them from the repository root:

```sh
python3 -I -B verify.py compatible-rebuild/cand/best_F.txt compatible-rebuild/cand/best_F.cert.json --compare gupta.txt
python3 -I -B -c "import sys; sys.path.insert(0, 'compatible-rebuild/tools'); from closure import closure, read; n, E = read('compatible-rebuild/cand/best_F.txt'); rel, ok, bad = closure(n, E); print(n, len(rel), ok, len(bad))"
```

The first is the integer checker `verify.py`, which shares no code with the search or `count.py`. It prints 1,235 reachable state triples and zero violations. The second rebuilds the reachable relation with a separate routine, `tools/closure.py`, and prints `14 1235 True 0`. The first check gives the same output under `python3 -I -B`, `-I -O -B` and `-I -B -W error`.

## Where the loss is

The loss sits in high-weight connector words on the edges 4→1, 0→4, 4→0, 0→5 and 0→6, and in the 146 words on the edge 7→2.

## Files

- `cand/best_F.txt` and `cand/best_F.cert.json`: the candidate automaton and its certificate.
- `gen/`: C programs for the search. `grow.c` inserts words greedily and lets the relation grow. `refill.c` inserts words while the relation stays fixed. `exch.c` ranks words by the cheapest set of entries whose removal lets them in. `schedule.sh` runs `grow` in passes with growth caps. Build with `cc -O2 -o gen/grow gen/grow.c` and likewise for the others.
- `tools/`: Python helpers. `closure.py` recomputes the relation and checks the layer and end conditions. `norm.py` applies insertions and writes a clean automaton. `rate.py` prints the rate for each prefix of states. `strip.py` and `prov.py` remove or classify entries by source. They need the upstream data files in a directory named by the `UPSTREAM` environment variable (`du.txt`, `wright.txt`, and `kir/0.txt` to `kir/15.txt`). Those files are not stored here.

The forbidden-entry list used by the search and the upstream downloads are left out. The candidate is built from CC0 and MIT material only, but this repository as a whole stays under CC BY-NC-SA 4.0. See [NOTICE](../NOTICE).
