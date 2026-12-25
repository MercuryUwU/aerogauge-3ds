#!/bin/bash
# gdbrun.sh <build> <tag> <i>: one run under Azahar's gdb stub; backtraces if it stopped
cd /home/user/ag; i=$3; P=$((24700+i)); d=/tmp/azS$i/.local/share/azahar-emu/sdmc/3ds/AeroGauge
(BUILD=$1 GDB=$P EVERY=1000 AZHOME=/tmp/azS$i DISP=:10$i tools/az.sh shots/$2$i ${4:-55} tests/boot.txt >/dev/null 2>&1) & R=$!
sleep 5
cat > /tmp/g$i.py <<EOF
import gdb,threading,time,os
gdb.execute("set pagination off"); gdb.execute("set confirm off"); gdb.execute("set remotetimeout 20")
gdb.execute("target remote localhost:$P")
def w():
    for _ in range(${5:-40}):
        time.sleep(1)
        try:
            if "STOPPED: frames" in open("$d/log.txt",errors="replace").read(): break
        except Exception: pass
    else: os._exit(0)
    gdb.post_event(lambda: gdb.execute("interrupt"))
threading.Thread(target=w,daemon=True).start()
gdb.execute("continue")
gdb.execute("info threads"); gdb.execute("thread apply all bt 14")
EOF
timeout 60 gdb-multiarch -batch -x /tmp/g$i.py $1/AeroGauge3DS > shots/$2$i.gdb 2>&1; wait $R
