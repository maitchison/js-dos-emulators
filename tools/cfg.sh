#!/bin/bash
cd "$(dirname "$0")/.."; source ~/emsdk/emsdk_env.sh 2>/dev/null
emcmake cmake -S . -B build/lite -G Ninja -DCMAKE_BUILD_TYPE=Release -DJSDOS_OPT=-O3 '-DJSDOS_EXTRA_CFLAGS=-DFURY_WASMJIT -DFURY_HOT_THRESHOLD=512 -DFURY_JIT_BATCH=50 -DFURY_CACHE_MB=32 -DFURY_MMX_INLINE -DFURY_MMX_MEMORY' -DCMAKE_EXE_LINKER_FLAGS=-Wl,--threads=1 -DFURY_LITE=ON "$@" 2>&1 | grep -A3 "CMake Error\|Generating done" | head
