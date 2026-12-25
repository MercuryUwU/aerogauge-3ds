#!/bin/bash
# sheet.sh <dir> <out.png> [glob] : contact sheet of the emulator window's two screens
d=$1; o=$2; g=${3:-m*.png}; n=$(ls $d/$g | wc -l); c=4; r=$(( (n+c-1)/c ))
i=0; rm -rf /tmp/sh$$; mkdir /tmp/sh$$; for f in $d/$g; do cp $f /tmp/sh$$/$(printf %03d $i).png; i=$((i+1)); done
ffmpeg -loglevel error -y -i /tmp/sh$$/%03d.png -vf "crop=334:482:333:222,scale=${W:-400}:-1:flags=lanczos,tile=${c}x$r" -frames:v 1 $o; rm -rf /tmp/sh$$
