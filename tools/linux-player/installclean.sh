#!/bin/sh
# QNX-side replace/clean/install for player 1.0.0.9, Store 1.0.0.13 and
# launchers 1.0.0.12.  Run over SSH as:
#   cat /accounts/devuser/haret/installclean.sh | sh
# pathtrust refuses to exec scripts from the share or /var/tmp; piping to sh
# is the working 4.3-compatible method.
PATH=/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/base/bin
R=/accounts/1000/shared/misc/linux-player
S=$R/linux-share
H=/accounts/devuser/haret
LOG=$H/installclean.log
exec > "$LOG" 2>&1
echo "=== INSTALL/CLEAN $(date) ==="

echo "--- close old cards"
for P in $(pidin ar 2>/dev/null | grep "com.linuxplayer" | grep -v grep | awk '{print $1}'); do
    kill -TERM "$P" 2>/dev/null
done
sleep 2
pidin ar 2>/dev/null | grep com.linuxplayer | grep -v grep || echo CARDS_CLOSED

echo "--- stop old launcher watchers"
for P in $(pidin ar 2>/dev/null | awk '$2 == "sh" || $2 == "tail" {print $1}'); do
    [ -n "$P" ] || continue
    if pidin -p "$P" fds 2>/dev/null | grep -q "launcherd.log"; then
        kill -TERM "$P" 2>/dev/null
        echo "killed watcher pid=$P"
    fi
done
sleep 1
rm -f "$S/launcherd.pid"

echo "--- stop old player"
PID=$(cat "$R/player.pid" 2>/dev/null)
echo "player pid=$PID"
[ -n "$PID" ] && kill -TERM "$PID" 2>/dev/null
n=0
while [ $n -lt 30 ] && [ -f "$R/player.pid" ]; do
    sleep 1
    n=$((n + 1))
done
PID=$(cat "$R/player.pid" 2>/dev/null)
[ -n "$PID" ] && kill -KILL "$PID" 2>/dev/null
for P in $(pidin ar 2>/dev/null | grep "temu -rw" | grep -v grep | awk '{print $1}'); do
    kill -KILL "$P" 2>/dev/null
done
rm -f "$R/player.pid"
echo "player stopped after ${n}s"

echo "--- clean old share state"
rm -f "$S/guest.cmd" "$S/app.request" "$S/input.events" "$S/store.cmd" \
      "$S/ui-startup.txt" "$S/card-input.log" "$S/app-card.log" \
      "$S/shell.request" "$S/app.cmd" "$S/app.launch" "$S/input.line" \
      "$S/heartbeat.txt"
rm -rf "$S/shells"
mkdir "$S/shells"
chmod 777 "$S/shells"
rm -f "$S/launchd.sh" "$S/inputd.sh" "$S/store-show.sh"
: > "$S/launcher.request"
: > "$S/launcher.status"
rm -f /var/tmp/*.bar /var/tmp/job.* 2>/dev/null
rm -f /pps/system/installer/upd/current/job.player* \
      /pps/system/installer/upd/current/job.store* \
      /pps/system/installer/upd/current/job.launcher* 2>/dev/null
chmod 755 "$S/app-launch.sh" "$S/app-mode.sh" "$S/input-once.sh" \
          "$S/start.sh" "$S/startui.sh" "$S/watchdog.sh" \
          "$S/run-console.sh" 2>/dev/null

echo "--- install player 1.0.0.9"
cp "$H/sys.linuxplayer.bar" /var/tmp/sys.linuxplayer.bar
chmod 644 /var/tmp/sys.linuxplayer.bar
J=/pps/system/installer/upd/current/job.player9
print "action::install\npackage_location::/var/tmp/sys.linuxplayer.bar\nextras::" > "$J"
chmod 666 "$J"
sleep 20
grep -E "^(result|progress)" "$J"

echo "--- install store 1.0.0.13"
cp "$H/com.linuxplayer.store.bar" /var/tmp/com.linuxplayer.store.bar
chmod 644 /var/tmp/com.linuxplayer.store.bar
J=/pps/system/installer/upd/current/job.store13
print "action::install\npackage_location::/var/tmp/com.linuxplayer.store.bar\nextras::" > "$J"
chmod 666 "$J"
sleep 20
grep -E "^(result|progress)" "$J"

echo "--- install launchers 1.0.0.12"
for spec in "xcalc:xcalc" "xeyes:xeyes" "aircrack-ng:aircrack_ng"; do
    p=${spec%%:*}
    bar=${spec##*:}
    cp "$S/launchers/$bar.bar" "/var/tmp/launcher-$p.bar"
    chmod 644 "/var/tmp/launcher-$p.bar"
    J="/pps/system/installer/upd/current/job.launcher.$p.v12"
    print "action::install\npackage_location::/var/tmp/launcher-$p.bar\nextras::" > "$J"
    chmod 666 "$J"
    sleep 15
    echo "--- $p"
    grep -E "^(result|progress)" "$J"
done

echo "--- restart watcher"
rm -f "$S/launcherd.pid"
( cat "$S/launcherd.sh" | sh -s > /dev/shmem/launcherd.log 2>&1 ) &
sleep 1
echo "start-player" >> "$S/launcher.request"
echo "--- wait for 720 guest boot"
sleep 45

echo "--- processes"
pidin ar 2>/dev/null | grep -E "linuxplayer|temu|com.linuxplayer" | grep -v grep || echo NO_PLAYER
echo "--- config"
grep -E "memory_size|width|height|Modes" "$R/tinyemu-alpine.cfg" "$S/xorg.conf" 2>&1 | sed -n '1,10p'
echo "--- guest heartbeat / xorg"
tail -n 5 "$S/heartbeat.txt" 2>&1
tail -n 8 "$S/xorg-live.log" 2>&1
echo "--- watcher log"
cat /dev/shmem/launcherd.log 2>&1
echo "--- shells"
ls -l "$S/shells" 2>&1
echo "=== DONE $(date) ==="
