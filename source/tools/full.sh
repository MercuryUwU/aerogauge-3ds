#!/bin/bash
# full.sh <secs> <slot:test>... : long runs side by side, a contact sheet each
cd /home/user/ag; s=$1; shift
for a in "$@"; do i=${a%%:*}; n=${a#*:}; (BUILD=${BUILD:-build-auto} EVERY=1000 AZHOME=/tmp/azS$i DISP=:10$i tools/az.sh shots/F$n $s tests/$n.txt >/dev/null 2>&1; W=300 tools/sheet.sh shots/F$n shots/F$n.png)& done >/dev/null 2>&1; wait; echo done
