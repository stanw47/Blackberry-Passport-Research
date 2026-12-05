#!/bin/sh
# Benign AutoRoot v4 addon: proves that btool runs /var/addons/*/init/start.sh
# as root at boot. Deployed to /var/addons/kexecboot/init/start.sh (0755).
# Keep it fast and non-blocking: btool sends stdout to /dev/null.

LOG=/var/rootdata/kexecboot.log

echo "--- addon start ---" >> "$LOG" 2>&1
/bin/date >> "$LOG" 2>&1
/bin/uname -a >> "$LOG" 2>&1

if [ -f /var/rootdata/boot.android ]; then
    echo "handoff flag present (phase 3+ will exec the kexec runner)" >> "$LOG" 2>&1
else
    echo "no handoff flag; leaving BB10 running" >> "$LOG" 2>&1
fi

echo "--- addon end ---" >> "$LOG" 2>&1
