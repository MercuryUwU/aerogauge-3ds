#!/bin/bash
# gdbq.sh <build> <tag> <i> [secs] [waitsecs]: like gdbrun.sh, dumps the external message queue when frozen
cd /home/user/ag; i=$3; P=$((24700+i)); d=/tmp/azS$i/.local/share/azahar-emu/sdmc/3ds/AeroGauge
rm -f $d/log.txt
(BUILD=$1 GDB=$P EVERY=1000 AZHOME=/tmp/azS$i DISP=:10$i tools/az.sh shots/$2$i ${4:-55} tests/boot.txt >/dev/null 2>&1) & R=$!
sleep 5
cat > /tmp/g$i.py <<EOF
import gdb,threading,time,os
def x(c):
    print("== "+c)
    try: gdb.execute(c)
    except Exception as e: print("ERR",e)
for c in ("set pagination off","set confirm off","set remotetimeout 20","set print pretty on","set max-value-size unlimited"): x(c)
x("target remote localhost:$P")
def w():
    for _ in range(${5:-40}):
        time.sleep(1)
        try:
            if "STOPPED: frames" in open("$d/log.txt",errors="replace").read(): break
        except Exception: pass
    else: os._exit(0)
    gdb.post_event(lambda: gdb.execute("interrupt"))
threading.Thread(target=w,daemon=True).start()
x("continue")
x("info threads")
q=gdb.parse_and_eval("external_messages")
print("inner", q["inner"]); print("sema"); x("p *('moodycamel::LightweightSemaphore'*)&*external_messages.sema._M_t._M_t._M_head_impl")
try:
    p=q["inner"]["producerListTail"]["_M_b"]["_M_p"]
    while int(p):
        print("PRODUCER",p,p.dereference())
        n=p.dereference()["next"]
        p=n.cast(p.type) if int(n) else n
except Exception as e: print("ERR",e)
x("ptype /o external_messages")
x("thread apply all bt 8")
EOF
timeout 65 gdb-multiarch -batch -x /tmp/g$i.py $1/AeroGauge3DS > shots/$2$i.gdb 2>&1; wait $R
