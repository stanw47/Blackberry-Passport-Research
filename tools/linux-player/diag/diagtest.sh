#!/bin/sh
export DISPLAY=:0
{
    echo "=== DATE ==="
    date
    echo "=== FREE ==="
    free
    echo "=== DF ==="
    df -h / /usr /tmp 2>&1
    echo "=== PS ==="
    ps
    echo "=== TOOLS ==="
    for t in xdotool xdpyinfo xwininfo timeout killall pkill; do
        printf "%s: " "$t"
        command -v "$t" 2>&1 || echo MISSING
    done
    echo "=== XDOTOOL ==="
    timeout 5 xdotool getmouselocation 2>&1
    echo "xdotool_rc=$?"
    echo "=== XDPYINFO ==="
    timeout 5 xdpyinfo 2>&1 | sed -n '1,20p'
    echo "xdpyinfo_rc=$?"
    echo "=== TREE ==="
    timeout 5 xwininfo -root -tree 2>&1 | sed -n '1,40p'
    echo "xwininfo_rc=$?"
    echo "=== APP DB ==="
    grep -E '^P:(xcalc|xeyes)$' /lib/apk/db/installed 2>&1
    echo "=== APP FILES ==="
    ls -l /usr/bin/xcalc /usr/bin/xeyes 2>&1
    echo "=== UI LOG ==="
    cat /tmp/ui.log 2>&1
    echo "=== TWM LOG ==="
    cat /tmp/twm.log 2>&1
    echo "=== XORG LOG TAIL ==="
    tail -80 /tmp/xorg.log 2>&1
    echo "=== XORG OUT ==="
    tail -40 /tmp/xorg.out 2>&1
} > /mnt/diagtest.txt 2>&1
