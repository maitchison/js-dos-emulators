#!/bin/bash
# fps.sh A B CORE FRAMES PAIRS: alternated harness races on emulator labels A and B, one at a time, into build/chk/fps.tsv
cd "$(dirname "$0")/.."
for i in $(seq $5); do o="$1 $2"; [ $((i%2)) = 0 ] && o="$2 $1"
  for l in $o; do u=$(cut -d' ' -f1 /proc/loadavg); T=90 tools/chk.sh $l $3-$4 $4 >/dev/null; f=build/chk/$l-$3-$4.log
    echo "$3	$l	$(sed -n 's/^race:.* s: \([0-9.]*\) fps.*/\1/p' $f)	load $u	$(sed -n 's/^emulator ready: *//p;s/^first frame -> finish: *//p' $f | tr '\n' ' ')	$(sed -n 's/^frame hashes: //p' $f)" | tee -a build/chk/fps.tsv; done; done
