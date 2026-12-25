#!/bin/bash
# az.sh <outdir> <seconds> <script or -> [api 0 software | 1 OpenGL | 2 Vulkan] : runs build-3ds/AeroGauge3DS.3dsx
# in Azahar on a virtual screen, a screenshot at each "AUTOTEST shot" and every ${EVERY:-10} s.
out=$1; secs=$2; script=$3; api=${4:-1}
G=/home/user/ag; HOMEDIR=${AZHOME:-/tmp/azhome}; D=${DISP:-:78}
rm -f "$out"/*.png "$out"/*.log "$out"/*.txt; mkdir -p "$out" $HOMEDIR/.config/azahar-emu $HOMEDIR/.local/share/azahar-emu/sdmc/3ds/AeroGauge/saves
SD=$HOMEDIR/.local/share/azahar-emu/sdmc/3ds/AeroGauge
printf '%s\n' '[Renderer]' 'graphics_api\default=false' "graphics_api=$api" 'frame_limit\default=false' "frame_limit=${LIMIT:-100}" 'resolution_factor\default=false' "resolution_factor=${RES:-1}" 'use_vsync\default=false' 'use_vsync=false' 'use_hw_shader\default=false' "use_hw_shader=${HWS:-true}" \
 '[System]' 'is_new_3ds\default=false' 'is_new_3ds=true' '[Miscellaneous]' 'log_filter\default=false' 'log_filter=*:Info Debug.Emulated:Debug' '[Debugging]' 'use_gdbstub\default=false' "use_gdbstub=$([ -n "$GDB" ] && echo true || echo false)" 'gdbstub_port\default=false' "gdbstub_port=${GDB:-24689}" '[UI]' 'confirmClose=false' 'firstStart=false' 'pauseWhenInBackground=false' > $HOMEDIR/.config/azahar-emu/qt-config.ini
cp $G/${BUILD:-build-3ds}/AeroGauge3DS.3dsx $SD/; [ -f $SD/aerogauge.n64.us.z64 ] || cp $G/rom.z64 $SD/aerogauge.n64.us.z64
rm -f $SD/AUTOTEST.TXT $SD/AUTOTEST.LOG $SD/log.txt; [ "$script" = - ] || cp "$script" $SD/AUTOTEST.TXT
export HOME=$HOMEDIR XDG_CONFIG_HOME=$HOMEDIR/.config XDG_DATA_HOME=$HOMEDIR/.local/share LC_ALL=C.UTF-8 QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
Xvfb $D -screen 0 1000x900x24 >/dev/null 2>&1 & X=$!
sleep 1
DISPLAY=$D /tmp/azahar-2127.1.1/squashfs-root/AppRun $SD/AeroGauge3DS.3dsx > $out/azahar.log 2>&1 & A=$!
trap 'kill $A; sleep 1; kill -9 $A; kill $X' EXIT 2>/dev/null
shot(){ DISPLAY=$D ffmpeg -loglevel error -y -draw_mouse 0 -f x11grab -video_size 1000x900 -i $D -frames:v 1 "$1"; }
seen=0; t0=$SECONDS; next=${EVERY:-10}
while [ $((SECONDS-t0)) -lt $secs ] && kill -0 $A 2>/dev/null; do
  sleep 0.5; n=$(cat $SD/AUTOTEST.LOG $SD/log.txt 2>/dev/null | grep -c "AUTOTEST shot")
  if [ "$n" -gt $seen ]; then seen=$n; name=$(cat $SD/AUTOTEST.LOG $SD/log.txt 2>/dev/null | grep "AUTOTEST shot" | tail -1 | sed 's/.*shot //;s/[^A-Za-z0-9_-].*//'); shot $out/m$(printf %02d $n)-$name.png; fi
  if [ $((SECONDS-t0)) -ge $next ]; then shot $out/t$(printf %03d $next).png; next=$((next+${EVERY:-10})); fi
done 2>/dev/null
cp $SD/log.txt $SD/AUTOTEST.LOG $out/ 2>/dev/null; true
