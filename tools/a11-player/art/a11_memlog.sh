#!/bin/sh
# Gate 2 memory trace: free memory plus per-process owned memory for the A11
# runtime.  Logs only; it never kills anything.
cd /accounts/devuser/a11art || exit 1
log=a11_memlog.log
echo "$(date) memlog start" >> "$log"
while true; do
    {
        date
        pidin info 2>/dev/null | grep FreeMem
        pidin -F "%a %N %M" 2>/dev/null |
            grep -e a11artprobe -e a11.home -e system_server -e a11dispd \
                 -e ext.services -e permissioncontroller -e networkstack
        echo ---
    } >> "$log"
    sleep 5
done
