#!/bin/sh
# Single-shot A11 memory guard.  Stops only the A11 runtime if free memory
# drops below the floor; stock BB10/QNX/root are never touched.
cd /accounts/devuser/a11art || exit 1
log=a11_guard.log
echo "$(date) guard start" >> "$log"
while true; do
    free=$(pidin info 2>/dev/null | awk -F'FreeMem:' '/FreeMem:/{split($2,a,"MB"); print a[1]}')
    if [ -n "$free" ] && [ "$free" -lt 100 ]; then
        slay -f -s 9 a11artprobe a11dispd 2>/dev/null
        echo "$(date) guard stopped A11 free=${free}MB" >> "$log"
        exit 0
    fi
    sleep 5
done
