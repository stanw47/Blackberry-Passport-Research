#!/bin/sh
# Run one app launch from the player.  The player writes /mnt/app.launch.
# The Store Tk UI hides itself via /mnt/store.cmd.  The app is detached from
# the serial console so it can never steal or block console input.
export DISPLAY=:0
line=$(cat /mnt/app.launch 2>/dev/null)
set -- $line
[ "$1" = "launch" ] || exit 0
pkg=$2
shift 2
cmd="$*"
[ -n "$pkg" ] || exit 0
[ -n "$cmd" ] || exit 0

if ! grep -q "^P:$pkg$" /lib/apk/db/installed; then
    echo "show" > /mnt/store.cmd 2>/dev/null
    exit 0
fi

# Stop the previous app, but only if the recorded PID still belongs to it.
if [ -f /tmp/current-app.pid ]; then
    pid=$(cat /tmp/current-app.pid 2>/dev/null)
    first=${cmd%% *}
    if [ -n "$pid" ] && [ -r "/proc/$pid/cmdline" ]; then
        if grep -qa "$first" "/proc/$pid/cmdline" 2>/dev/null; then
            kill "$pid" 2>/dev/null
        fi
    fi
    rm -f /tmp/current-app.pid
fi

sh -c "$cmd </dev/null >/tmp/app.log 2>&1 & echo \$! > /tmp/current-app.pid"

# If the app died immediately, put the Store back instead of leaving a black
# card.  (Long-lived apps survive this check.)
sleep 1
pid=$(cat /tmp/current-app.pid 2>/dev/null)
if [ -n "$pid" ] && ! kill -0 "$pid" 2>/dev/null; then
    echo "show" > /mnt/store.cmd 2>/dev/null
fi
