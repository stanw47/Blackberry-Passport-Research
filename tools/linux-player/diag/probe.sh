#!/bin/sh
export DISPLAY=:0
{
    echo "=== DATE ==="
    date
    echo "=== XDOTOOL ==="
    timeout 15 xdotool getmouselocation 2>&1
    echo "xdotool_rc=$?"
    echo "=== XSETROOT ==="
    timeout 15 xsetroot -solid "#ff0000" 2>&1
    echo "xsetroot_rc=$?"
    echo "=== TREE ==="
    timeout 25 xwininfo -root -tree 2>&1 | sed -n '1,45p'
    echo "xwininfo_rc=$?"
    echo "=== XORG TASKS ==="
    for t in /proc/43/task/*; do
        echo "--- $t"
        cat "$t/syscall" 2>&1
        echo "wchan: $(cat "$t/wchan" 2>&1)"
    done
    echo "=== LOADAVG ==="
    cat /proc/loadavg 2>&1
} > /mnt/probe.txt 2>&1
