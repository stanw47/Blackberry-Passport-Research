#!/bin/sh
# Test the real flow: hide the Store, launch xeyes (plain Xlib, no fonts),
# capture the window tree, then show the Store again.
export DISPLAY=:0
OUT=/mnt/eyetest.txt
exec > "$OUT" 2>&1
echo "=== START $(date) ==="
echo "--- hide store"
echo hide > /mnt/store.cmd
sleep 3
echo "--- tree hidden"
timeout -s KILL 5 xwininfo -root -tree | sed -n '1,25p'
echo "hidden_tree_rc=$?"
echo "--- start xeyes"
xeyes </dev/null >/tmp/xeyes.log 2>&1 &
pid=$!
echo "xeyes_pid=$pid"
sleep 4
echo "--- tree xeyes"
timeout -s KILL 8 xwininfo -root -tree | sed -n '1,45p'
echo "xeyes_tree_rc=$?"
echo "--- ps"
ps
echo "--- xeyes log"
cat /tmp/xeyes.log 2>&1
echo "--- show store"
echo show > /mnt/store.cmd
sleep 3
echo "--- tree shown"
timeout -s KILL 5 xwininfo -root -tree | sed -n '1,25p'
echo "shown_tree_rc=$?"
echo "--- kill xeyes"
kill -9 "$pid" 2>/dev/null
echo "=== DONE $(date) ==="
