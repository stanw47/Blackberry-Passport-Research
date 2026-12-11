#!/bin/sh
# Guest-side app launcher: watches the 9P share for "launch <pkg> <cmd>".
export DISPLAY=:0
touch /mnt/app.request 2>/dev/null
chmod 666 /mnt/app.request 2>/dev/null
tail -f /mnt/app.request | while read -r line; do
    set -- $line
    [ "$1" = "launch" ] || continue
    pkg=$2
    shift 2
    cmd="$*"
    [ -n "$pkg" ] || continue
    [ -n "$cmd" ] || continue
    if grep -q "^P:$pkg$" /lib/apk/db/installed; then
        sh -c "$cmd >/dev/null 2>&1 &"
    fi
done
