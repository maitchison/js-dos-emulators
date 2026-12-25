#!/bin/bash
# undef.sh: after a failed link, each undefined symbol and the objects that want it
grep -E "error:.*undefined symbol" "$(dirname "$0")/../build/lite.log" | sed -E 's/.*\/([^/]*)\.o: undefined symbol: (.*)/\2\t\1/' | sort | awk -F'\t' '{a[$1]=a[$1]" "$2} END{for(k in a) print k " <-" a[k]}' | sort | cut -c1-${W:-200}
