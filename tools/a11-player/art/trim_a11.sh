#!/bin/sh
# Kill only optional A11 app processes when the watchdog sees memory pressure.
# Home and the system server are never matched here.
LOG=/accounts/devuser/a11art/zy_boot.txt
for pkg in android.ext.services com.android.permissioncontroller; do
    pid=$(grep "Start proc .*:$pkg" "$LOG" 2>/dev/null | tail -1 | \
        sed -n 's/.*Start proc \([0-9][0-9]*\):.*/\1/p')
    [ -n "$pid" ] || continue
    [ -d /proc/$pid ] || continue
    grep a11artprobe /proc/$pid/cmdline >/dev/null 2>&1 || continue
    slay -f -s 9 $pid 2>/dev/null && echo "TRIM killed $pkg pid=$pid"
done
exit 0
