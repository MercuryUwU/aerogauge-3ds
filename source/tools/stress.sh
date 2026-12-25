#!/bin/bash
# stress.sh <build dir> <tag> <count> <secs> <script>: parallel runs, reports freezes
cd /home/user/ag; for i in $(seq $3); do d=/tmp/azS$i/.local/share/azahar-emu/sdmc/3ds/AeroGauge; mkdir -p $d; (BUILD=$1 EVERY=1000 AZHOME=/tmp/azS$i DISP=:10$i tools/az.sh shots/$2$i $4 $5 2>/dev/null)& done >/dev/null 2>&1; wait
for i in $(seq $3); do L=shots/$2$i/log.txt; echo "$2$i: stopped=$(grep -c "STOPPED: frames" $L) overruns=$(grep -c "audio frames in flight" $L) inexact=$(grep -c "inexact" $L) last-frames=$(grep -c ^stats $L)"; done
