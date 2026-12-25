#!/bin/bash
# commit.sh MESSAGE: commit the core's branch if it changed, then this one, with the last line of build/sizes.tsv
cd "$(dirname "$0")/.."; T=$'\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>'
git -C native/dosbox-x diff --quiet || git -C native/dosbox-x commit -qam "FURY_LITE: $1$T"
cp build/sizes.tsv fury/lite-sizes.tsv; git add fury/lite-sizes.tsv native/jsdos/lite native/jsdos src targets tools native/dosbox-x 2>/dev/null
git commit -qm "FURY_LITE: $1$T" -- fury/lite-sizes.tsv native/jsdos src targets tools native/dosbox-x; git log --oneline | head -1
