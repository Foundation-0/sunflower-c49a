#!/bin/sh
# schedule.sh start.txt prefix "g1 g2 ..."  : run grow passes with growth caps, each to convergence
# Build gen/grow first: cc -O2 -o gen/grow gen/grow.c
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
cur=$1; p=$2; k=0
for g in $3; do
  while :; do
    k=$((k+1)); nxt=$p$k.txt
    "$here/gen/grow" $cur $p$k.ins 1073741824 $g ${FORBID:-/dev/null} 2> $p$k.log
    a=$(wc -l < $p$k.ins | tr -d ' ')
    KEEP=1 python3 -B "$here/tools/norm.py" $cur $nxt $p$k.ins > $p$k.norm
    r=$(python3 "$here/tools/rate.py" $nxt | tail -1)
    echo "pass $k cap $g accepted $a $(cat $p$k.norm) rate $r"
    cur=$nxt
    [ "$a" -eq 0 ] && break
  done
done
echo FINAL $cur
