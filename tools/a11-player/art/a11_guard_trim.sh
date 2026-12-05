#!/bin/sh
# A11 memory guard/trimmer.
# It never touches stock BB10/QNX.  It kills optional A11 app processes first;
# only if the runtime still falls below 80 MB does it stop A11 entirely.
cd /accounts/devuser/a11art || exit 1
log=a11_guard.log
pc_kills=0
es_kills=0
ns_kills=0
echo "$(date) trim guard start" >> "$log"
while true; do
    free=$(pidin info 2>/dev/null | awk -F'FreeMem:' '/FreeMem:/{split($2,a,"MB"); print a[1]}')
    if [ -z "$free" ]; then
        sleep 2
        continue
    fi
    if [ "$free" -lt 700 ]; then
        if [ "$pc_kills" -lt 3 ]; then
            slay -f -s 9 com.android.permissioncontroller 2>/dev/null &&
                echo "$(date) trim permissioncontroller free=${free}MB" >> "$log"
            pc_kills=$((pc_kills + 1))
        fi
        if [ "$es_kills" -lt 3 ]; then
            slay -f -s 9 android.ext.services 2>/dev/null &&
                echo "$(date) trim ext.services free=${free}MB" >> "$log"
            es_kills=$((es_kills + 1))
        fi
    fi
    if [ "$free" -lt 450 ] && [ "$ns_kills" -lt 2 ]; then
        slay -f -s 9 com.android.networkstack.process 2>/dev/null &&
            echo "$(date) trim networkstack free=${free}MB" >> "$log"
        ns_kills=$((ns_kills + 1))
    fi
    if [ "$free" -lt 80 ]; then
        slay -f -s 9 a11artprobe a11dispd 2>/dev/null
        echo "$(date) guard stopped A11 free=${free}MB" >> "$log"
        exit 0
    fi
    sleep 2
done
