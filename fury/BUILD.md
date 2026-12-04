# jit-0111b (JIT sleep fix on jit-0111)

jit-0111 below plus one change, `native/jsdos/jsdos-asyncify.cpp` (fury-kd2j4):
when a JSPI sleep wakes, it records the time it woke, not the time it
began. Before, `sleep_time` stayed 0 and the next skippable yield came 24 ms
after the previous one began rather than 24 ms after the page answered.
`native/dosbox-x` is unchanged (`814289538`). Same flags and toolchain as
jit-0111.

---

# jit-0111 (Airtime 0.11.1 web JIT candidate)

The controller build below (`b8cfaa5`) with the web JIT changes of
`fury-j521l` merged in (fury-cjinl): hot threshold 512, hot blocks compiled
50 to a shared module, a 32 MB code cache, the live-module cap per browser
(Chrome's 32768), and MMX as wasm SIMD. `native/dosbox-x` is dosbox-x branch
`fury-jit-0111`: `971acb44d8` merged with dosbox-x `fury-j521l`.

Built with Emscripten 6.0.9, configured as below but with

    '-DJSDOS_EXTRA_CFLAGS=-DFURY_WASMJIT -DFURY_HOT_THRESHOLD=512 -DFURY_JIT_BATCH=50 -DFURY_CACHE_MB=32 -DFURY_MMX_INLINE -DFURY_MMX_MEMORY'

then `ninja -C build/release wdosbox-x-jspi`.

---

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
