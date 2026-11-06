#!/bin/sh
# A11 memory guard/trimmer for Gate 2.
# Only A11 app processes are candidates; stock BB10/QNX is never touched.
# The floor is deliberately lower than the first guard so a transient
# MultiDex/class-load spike can recover; it still stops A11 before stock is
# squeezed.
cd /accounts/devuser/a11art || exit 1
log=a11_guard.log
pc_kills=0
es_kills=0
ns_kills=0
ticks=0
echo "$(date) trim2 guard start" >> "$log"
while true; do
    free=$(pidin info 2>/dev/null | awk -F'FreeMem:' '/FreeMem:/{split($2,a,"MB"); print a[1]}')
    if [ -z "$free" ]; then
        sleep 2
        continue
    fi
    ticks=$((ticks + 1))
    if [ $((ticks % 5)) -eq 0 ]; then
        echo "$(date) guard tick free=${free}MB" >> "$log"
    fi
    if [ "$free" -lt 350 ] && [ "$es_kills" -lt 1 ]; then
        slay -f -s 9 android.ext.services 2>/dev/null &&
            echo "$(date) trim ext.services free=${free}MB" >> "$log"
        es_kills=$((es_kills + 1))
    fi
    if [ "$free" -lt 300 ] && [ "$pc_kills" -lt 1 ]; then
        slay -f -s 9 com.android.permissioncontroller 2>/dev/null &&
            echo "$(date) trim permissioncontroller free=${free}MB" >> "$log"
        pc_kills=$((pc_kills + 1))
    fi
    if [ "$free" -lt 220 ] && [ "$ns_kills" -lt 1 ]; then
        slay -f -s 9 com.android.networkstack.process 2>/dev/null &&
            echo "$(date) trim networkstack free=${free}MB" >> "$log"
        ns_kills=$((ns_kills + 1))
    fi
    if [ "$free" -lt 30 ]; then
        slay -f -s 9 a11artprobe a11dispd 2>/dev/null
        echo "$(date) guard stopped A11 free=${free}MB" >> "$log"
        exit 0
    fi
    sleep 2
done
