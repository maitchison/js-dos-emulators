#!/bin/bash
# sound.sh LABEL...: the site's sound check (sitetest.py bench: audio mode dumps 24 MB, which 0.13 has no room for) on 0.13 for each label in turn, its files under build/sound
cd "$(dirname "$0")/.."; R=$PWD/build/sound; n=0
for l in "$@"; do n=$((n+1)); echo "load $(cut -d' ' -f1 /proc/loadavg)"
  FURY_ROOT=$R timeout 170 python3 ~/fury/hdrv/py/sitetest.py bench --site ~/.cache/fury/web/beta --exe ~/fury/.worktrees/airtime0130b5/hdos/out/airtimejs.exe --emu $l --label $n-$l --frames 3600 --timeout 130 --skip 22 2>&1 | grep -v "^fury: page" | cut -c1-230 | tail -12; done
