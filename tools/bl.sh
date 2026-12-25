#!/bin/bash
# bl.sh NOTE: build the lite target and append its size to build/sizes.tsv
cd "$(dirname "$0")/.."; source ~/emsdk/emsdk_env.sh 2>/dev/null
nice -n 10 ninja -k 30 -j6 -C build/lite wdosbox-x-jspi > build/lite.log 2>&1
r=$?; grep -E "error:|undefined symbol|FAILED|warning: function sig" build/lite.log | sort -u | cut -c1-220 | head -${N:-60}
[ $r = 0 ] && { s=$(tools/size.sh build/lite/wdosbox-x-jspi.{wasm,js}); echo "$1	$(echo $s)" | tee -a build/sizes.tsv; }
