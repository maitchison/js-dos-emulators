# fury-joystick-20261204

The js-dos emulators build that ninetysix.io serves to browsers with JSPI, as
`wdosbox-x-jspi.js` / `wdosbox-x-jspi.wasm`. Browsers without JSPI get
js-dos's stock 8.4.1 build.

Source: this commit. It is `fury-audio-rc2-sarfix` (`47c228c`, with the
`native/dosbox-x` submodule pointed at `maitchison/dosbox-x`, js-dos's own repo
not having our commits, and pinned to `971acb44d8`, tag `fury-audio-rc2-sarfix`
there) plus `52603df`: the page's controller on the gameport, the backend event
`wc-joystick` calling `joystickState` in `src/dos/dosbox/cpp/worker-protocol.cpp`.

Built with Emscripten 6.0.9.

Configure (emsdk; Ninja):

    emcmake cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release -DJSDOS_OPT=-O3 '-DJSDOS_EXTRA_CFLAGS=-DFURY_WASMJIT -DFURY_HOT_THRESHOLD=1' -DCMAKE_EXE_LINKER_FLAGS=-Wl,--threads=1

These are the flags its configure log recorded. Then `ninja -C build/release`.

When a site installs the build, its emulator JS files get one change:
`disk-activity.js` (here) is inserted, to count guest file reads for the
page's disk light. Both the JSPI build and the stock fallback get it.

Licence: GPL v2 (`LICENSE`), as js-dos and DOSBox-X.
