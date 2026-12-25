#!/bin/bash
# rank.sh [N]: relink with a map, keep wasm-ld's own output, and rank the object files by compressed size (tools/fnbr.py)
cd "$(dirname "$0")/.."; source ~/emsdk/emsdk_env.sh 2>/dev/null; mkdir -p build/map2/tmp
c=$(ninja -C build/lite -t commands wdosbox-x-jspi | tail -1); c=${c//-o wdosbox-x-jspi.js/-Wl,-Map=..\/map2\/m.map -o ..\/map2\/m.js}
(cd build/lite && EMCC_DEBUG=1 EMCC_TEMP_DIR=$PWD/../map2/tmp bash -c "$c") > build/map2/log 2>&1 || tail -3 build/map2/log
f=$(find build/map2/tmp /tmp/emscripten_temp -name "emcc-01-base.wasm" -newer build/map2/raw.wasm 2>/dev/null | head -1); cp "$f" build/map2/raw.wasm; python3 tools/fnbr.py ${1:-60}
