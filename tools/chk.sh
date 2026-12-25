#!/bin/bash
# chk.sh LABEL BUNDLE FRAMES [ARGS]: one harness run in headless Chrome, logged in build/chk
C=~/fury/.artifacts/lite/build/chk; cd ~/fury; l=$1; b=$2; f=$3; shift 3
./hdrv/fury jsdos check --no-record --jspi --build $l --frames $f --bundle $C/$b.jsdos --prog "airtime&frames=$f" --timeout ${T:-60} "$@" > $C/$l-$b.log 2>&1
grep -v "running:" $C/$l-$b.log | tail -${N:-12} | cut -c1-400
