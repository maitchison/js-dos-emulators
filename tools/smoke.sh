#!/bin/bash
# smoke.sh: install build/lite as lite-wip, race 900 frames on each core, and compare the hashes with jit-0111b's
cd "$(dirname "$0")/.."; tools/inst.sh lite-wip >/dev/null; rm -f build/chk/lite-wip-{dynamic,normal}-900.log
T=100 tools/chk.sh lite-wip dynamic-900 900 >/dev/null & sleep 1; T=100 tools/chk.sh lite-wip normal-900 900 >/dev/null; wait
for c in dynamic normal; do
  if grep -q "frame0448.fbr 307216:39f25a90, frame0899.fbr 307216:eeb30274" build/chk/lite-wip-$c-900.log; then echo "$c ok: $(grep -h race: build/chk/lite-wip-$c-900.log)"
  else echo "$c DIFFERS"; tail -15 build/chk/lite-wip-$c-900.log | cut -c1-300; fi
done
