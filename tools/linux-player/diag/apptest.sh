#!/bin/sh
# Controlled app test: run after a clean boot.
# 1. Verify X answers.  2. Launch xcalc.  3. Capture state.  4. Kill xcalc.
# 5. Check whether the X server recovers.
export DISPLAY=:0
OUT=/mnt/apptest.txt
exec > "$OUT" 2>&1
echo "=== START $(date) ==="
echo "--- baseline xdotool"
timeout -s KILL 5 xdotool getmouselocation
echo "baseline_xdo_rc=$?"
echo "--- baseline tree"
timeout -s KILL 5 xwininfo -root -tree | sed -n '1,20p'
echo "baseline_tree_rc=$?"
echo "--- start xcalc"
xcalc </dev/null >/tmp/xcalc.log 2>&1 &
pid=$!
echo "xcalc_pid=$pid"
sleep 6
echo "--- state after 6s"
ps
echo "--- xorg tasks"
for t in /proc/43/task/*; do
    echo "task $t"
    cat "$t/syscall" 2>&1
    echo "wchan=$(cat "$t/wchan" 2>&1)"
done
echo "--- dmesg"
dmesg 2>&1 | tail -40
echo "--- tree after 6s"
timeout -s KILL 10 xwininfo -root -tree | sed -n '1,30p'
echo "tree_rc=$?"
echo "--- kill xcalc $pid"
kill -9 "$pid" 2>/dev/null
sleep 3
echo "--- after kill xdotool"
timeout -s KILL 5 xdotool getmouselocation
echo "after_kill_xdo_rc=$?"
echo "--- after kill tree"
timeout -s KILL 5 xwininfo -root -tree | sed -n '1,20p'
echo "after_kill_tree_rc=$?"
echo "--- ps after kill"
ps
echo "=== DONE $(date) ==="
