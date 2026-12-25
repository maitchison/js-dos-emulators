#!/bin/bash
# map.sh [N]: relink with a map and list the largest contributions (tools/mapsize.py)
cd "$(dirname "$0")/.."; source ~/emsdk/emsdk_env.sh 2>/dev/null; mkdir -p build/map2
c=$(ninja -C build/lite -t commands wdosbox-x-jspi | tail -1)
c=${c//-o wdosbox-x-jspi.js/-Wl,-Map=..\/map2\/m.map -o ..\/map2\/m.js}
(cd build/lite && eval "$c") >build/map2/log 2>&1 || tail -3 build/map2/log
python3 tools/mapsize.py build/map2/m.map ${1:-60}
