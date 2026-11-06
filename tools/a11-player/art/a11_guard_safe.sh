#!/bin/sh
# Minimal A11 safety guard for Gate 2.  Never touches stock; stops only the
# A11 runtime if QNX free memory falls below the emergency floor.
cd /accounts/devuser/a11art || exit 1
log=a11_guard.log
echo "$(date) safe guard start" >> "$log"
while true; do
    free=$(pidin info 2>/dev/null | awk -F'FreeMem:' '/FreeMem:/{split($2,a,"MB"); print a[1]}')
    if [ -n "$free" ] && [ "$free" -lt 40 ]; then
        slay -f -s 9 a11artprobe a11dispd 2>/dev/null
        echo "$(date) safe guard stopped A11 free=${free}MB" >> "$log"
        exit 0
    fi
    sleep 2
done
