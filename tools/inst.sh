#!/bin/bash
# inst.sh LABEL: install build/lite as an emulator label of the harness (never the default one)
cd "$(dirname "$0")/.."; O=build/inst; rm -rf $O; mkdir -p $O
cp build/lite/wdosbox-x-jspi.{js,wasm} $O/; [ -f build/lite/wdosbox-x-jspi.js.symbols ] && cp build/lite/wdosbox-x-jspi.js.symbols $O/
cp ~/.cache/fury/jsdos/8.4.1/emulators/wdosbox-x.{js,wasm,js.symbols} $O/
(cd ~/fury && ./hdrv/fury jsdos install-emu ~/fury/.artifacts/lite/$O $1) | tail -1
