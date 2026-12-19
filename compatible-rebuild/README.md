# Rebuild without Du and Wright entries

This folder holds an audit. It asks how much of the main bound depends on edge entries adapted from G. Du and Devin Wright.

## What was excluded

The rebuild started from this repository's `automaton.txt` and removed the 248 entries that are Du's or Wright's own (241 from Du, 7 from Wright). Entries that Du or Wright share with Kirschenman's blocks (MIT) or Gupta's additions (CC0) were kept. State 5 then had no incoming entries and was dropped, leaving 14 states. The stripped automaton certifies about 1.5716765.

A greedy insertion search (`gen/grow.c`) then added words back. It was barred from re-adding any of Du's or Wright's own entries. This is a simpler search than the one behind the main result, which also exchanged entries and added states. Without the bar, the same greedy search reaches about 1.5716889, but only by re-finding 240 of the excluded entries.

The candidate holds 2,083 entries from Kirschenman, 95 of Gupta's own, and none that are Du's or Wright's own. The rest come from this work. The layout of states 4 to 7 still follows Du's and Wright's constructions.

## Result

The candidate in [cand/](cand/) has 14 states, 99 edges and 6,045 words. It certifies

C49 > 1.571678226425072701

The main result in this repository is 1.571689079515775735. The rebuild is about 1.1e-5 lower. It is still above Gupta's 1.571642688886500504.

Two checkers that share no code agree on the candidate. Run them from the repository root:

```sh
python3 -I -B verify.py compatible-rebuild/cand/best_F.txt compatible-rebuild/cand/best_F.cert.json --compare gupta.txt
python3 -I -B -c "import sys; sys.path.insert(0, '.'); import certify, count; from pathlib import Path; p = Path('compatible-rebuild/cand/best_F.txt'); c = certify.certify(certify.transfer(p)); print('bound >', c['bound'], 'states', c['n']); count.replay(p)"
```

The first is the integer checker `verify.py`. The second uses `certify.py` and `count.py`, which share no code with `verify.py`. Both give the bound 1571678226425072701/10^18 and 1,235 reachable state triples with zero violations. Each prints the same output under `python3 -I -B`, `-I -O -B` and `-I -B -W error`. `tools/closure.py` gives a third look at the relation and prints `14 1235 True 0`.

## Where the loss is

The loss sits in high-weight connector words on the edges 4→1, 0→4, 4→0, 0→5 and 0→6, and in the 146 words on the edge 7→2.

## Files

- `cand/best_F.txt` and `cand/best_F.cert.json`: the candidate automaton and its certificate.
- `gen/`: C programs for the search. `grow.c` inserts words greedily and lets the relation grow. `refill.c` inserts words while the relation stays fixed. `exch.c` ranks words by the cheapest set of entries whose removal lets them in. `schedule.sh` runs `grow` in passes with growth caps. Build with `cc -O2 -o gen/grow gen/grow.c` and likewise for the others.
- `tools/`: Python helpers. `closure.py` recomputes the relation and checks the layer and end conditions. `norm.py` applies insertions and writes a clean automaton. `rate.py` prints the rate for each prefix of states. `strip.py` and `prov.py` remove or classify entries by source. They need the upstream data files in a directory named by the `UPSTREAM` environment variable (`du.txt`, `wright.txt`, and `kir/0.txt` to `kir/15.txt`). Those files are not stored here.

The forbidden-entry list used by the search and the upstream downloads are left out. The candidate still follows Du's and Wright's state layout, and this repository as a whole stays under CC BY-NC-SA 4.0. See [NOTICE](../NOTICE).
