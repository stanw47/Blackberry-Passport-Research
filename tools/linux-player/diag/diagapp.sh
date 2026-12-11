#!/bin/sh
export DISPLAY=:0
{
    echo "=== PS ==="
    ps
    echo "=== FREE ==="
    free
    echo "=== TREE ==="
    timeout 5 xwininfo -root -tree 2>&1 | sed -n '1,80p'
    echo "xwininfo_rc=$?"
    echo "=== APP LOG ==="
    cat /tmp/xcalc.log /tmp/app.log 2>&1
    echo "=== UI LOG ==="
    cat /tmp/ui.log 2>&1
    echo "=== TWM LOG ==="
    cat /tmp/twm.log 2>&1
    echo "=== XORG LOG TAIL ==="
    tail -120 /tmp/xorg.log 2>&1
} > /mnt/diagapp.txt 2>&1
