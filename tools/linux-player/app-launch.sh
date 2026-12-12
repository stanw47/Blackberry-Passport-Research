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

# Stop the previous app, but only if the recorded PID still belongs to the
# command we started last time (never a recycled unrelated PID).
if [ -f /tmp/current-app.pid ]; then
    pid=$(cat /tmp/current-app.pid 2>/dev/null)
    prev=$(cat /tmp/current-app.cmd 2>/dev/null)
    prevfirst=${prev%% *}
    if [ -n "$pid" ] && [ -n "$prevfirst" ] && [ -r "/proc/$pid/cmdline" ]; then
        if grep -qa "$prevfirst" "/proc/$pid/cmdline" 2>/dev/null; then
            kill "$pid" 2>/dev/null
        fi
    fi
    rm -f /tmp/current-app.pid
fi

printf '%s\n' "$cmd" > /tmp/current-app.cmd
sh -c "$cmd </dev/null >/tmp/app.log 2>&1 & echo \$! > /tmp/current-app.pid"

# No window manager: grow the app's first visible window to the full 720x720
# guest screen as soon as it appears.  xcalc can take a while to map.
(
    sleep 1
    n=0
    while [ $n -lt 600 ]; do
        wid=$(timeout 3 xdotool search --onlyvisible --name '.*' 2>/dev/null | tail -n 1)
        if [ -n "$wid" ]; then
            timeout 3 xdotool windowmove "$wid" 0 0 2>/dev/null
            timeout 3 xdotool windowsize "$wid" 720 720 2>/dev/null
            break
        fi
        sleep 1
        n=$((n+1))
    done
) &

# If the app died immediately, put the Store back instead of leaving a black
# card.  (Long-lived apps survive this check.)
sleep 1
pid=$(cat /tmp/current-app.pid 2>/dev/null)
if [ -n "$pid" ] && ! kill -0 "$pid" 2>/dev/null; then
    echo "show" > /mnt/store.cmd 2>/dev/null
fi
