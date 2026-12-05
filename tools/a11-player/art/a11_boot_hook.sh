#!/bin/sh
# a11_boot_hook.sh - take over the stock player at player start, after root.
# Runs in the stock player domain (android_root).  It kills only the stock
# Android core processes; the BB10 navigator/launcher are root/nto and remain.
P=/accounts/devuser/a11art
CORE=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/scripts/a11core
A11BIN=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/scripts
LOG=/dev/shmem/a11_boot_hook.log
export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll
export PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin
exec >> "$LOG" 2>&1
echo "hook start $(date) pid=$$"
[ -x "$CORE" ] || { echo "missing in-tree a11core"; exit 0; }
if [ -f /tmp/a11_hook_done ]; then
    echo "hook already done"
    exit 0
fi

i=0
root_ok=0
while [ $i -lt 120 ]; do
    if echo "echo root_ok > /var/rootdata/a11_root_probe" | /base/bin/__root >/dev/null 2>&1; then
        root_ok=1
        break
    fi
    sleep 1
    i=`expr $i + 1`
done
echo "root_ok=$root_ok after ${i}s"
[ "$root_ok" = 1 ] || { echo "no root; leaving stock player"; exit 0; }

# Kill the stock Android core while it is still starting.  Do not touch the
# root/nto navigator, launcher, or the shell card.  Match only Android core
# process command lines and the target app process.
kill_stock_core() {
    for d in /proc/[0-9]*; do
        p=${d#/proc/}
        [ "$p" = "$$" ] && continue
        f="$d/cmdline"
        [ -f "$f" ] || continue
        own=`ls -ld "$d/as" 2>/dev/null | awk '{print $3}'`
        if /usr/bin/grep -q -e system_server -e zygote -e android_launcher -e app_process -e "free.rm.skytube" "$f" 2>/dev/null; then
            echo "kill app/core $p owner=$own"
            kill -9 "$p" 2>/dev/null
        elif [ "$own" = "android_root" ] && /usr/bin/grep -q -e '^init' "$f" 2>/dev/null; then
            echo "kill stock init $p"
            kill -9 "$p" 2>/dev/null
        fi
    done
}

# Watch for 30 seconds; android_launcher execs stock init in parallel with
# this hook, so a one-shot kill can race it.
(
    n=0
    while [ $n -lt 30 ]; do
        kill_stock_core
        sleep 1
        n=`expr $n + 1`
    done
) &
echo "stock core killer pid=$!"
sleep 4

A11_APP_UID=${A11_APP_UID:-101911000}
A11_APP_GID=${A11_APP_GID:-10191}
A11_PROBE=$A11BIN/a11artprobe
export A11_APP_UID A11_APP_GID A11BIN A11_PROBE
cd "$P" || exit 1
"$CORE" >> /dev/shmem/a11_core_hook.log 2>&1 &
echo "a11core pid=$!"
touch /tmp/a11_hook_done
echo "hook done $(date)"
