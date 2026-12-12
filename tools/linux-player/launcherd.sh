#!/bin/sh
# Root-side launcher installer: watches the 9P share for app requests,
# installs the matching generated launcher BAR through the stock installer.
S=/accounts/1000/shared/misc/linux-player/linux-share
REQ=$S/launcher.request
STATUS=$S/launcher.status
MAP=$S/launcher-map.txt
PIDFILE=$S/launcherd.pid

# One watcher only: repeated start scripts must not duplicate installs.
if [ -f "$PIDFILE" ]; then
    p=$(cat "$PIDFILE" 2>/dev/null)
    if [ -n "$p" ] && [ "$p" != "$$" ] && kill -0 "$p" 2>/dev/null; then
        echo "launcherd already running pid=$p"
        exit 0
    fi
fi
echo $$ > "$PIDFILE"
trap 'rm -f "$PIDFILE"' EXIT

touch "$REQ" "$STATUS" 2>/dev/null
chmod 666 "$REQ" "$STATUS" 2>/dev/null

tail -f "$REQ" | while read line; do
    set -- $line
    action=$1
    pkg=$2
    [ -n "$action" ] || continue

    if [ "$action" = "start-player" ]; then
        PID=/accounts/1000/shared/misc/linux-player/player.pid
        if [ -f "$PID" ]; then
            p=$(cat "$PID")
            if kill -0 "$p" 2>/dev/null; then
                echo "ok start-player running" >> "$STATUS"
                continue
            fi
        fi
        R=/var/rootdata/linuxplayer
        rm -rf "$R"
        mkdir -p "$R"
        cp -R /apps/sys.linuxplayer.*/native/sbin "$R/" 2>/dev/null
        cp -R /apps/sys.linuxplayer.*/native/share "$R/" 2>/dev/null
        chmod +x "$R/sbin/linuxplayer" "$R/sbin/temu" 2>/dev/null
        /proc/boot/pathtrust "!$R/sbin/linuxplayer" >/dev/null 2>&1
        /proc/boot/pathtrust "!$R/sbin/temu" >/dev/null 2>&1
        "$R/sbin/linuxplayer" > "$R/stdout.log" 2>&1 &
        echo "ok start-player" >> "$STATUS"
        continue
    fi

    [ "$action" = "install" ] || continue
    [ -n "$pkg" ] || continue

    set -- $(awk -v p="$pkg" '$1==p {print $2, $3; exit}' "$MAP")
    bar=$1
    dname=$2
    if [ -z "$bar" ] || [ -z "$dname" ]; then
        echo "fail $pkg no-map" >> "$STATUS"
        continue
    fi
    if [ -d "/apps/$dname" ]; then
        echo "ok $pkg already" >> "$STATUS"
        continue
    fi
    cp "$S/launchers/$bar" "/var/tmp/launcher-$pkg.bar" 2>/dev/null
    if [ $? -ne 0 ]; then
        echo "fail $pkg copy" >> "$STATUS"
        continue
    fi
    chmod 644 "/var/tmp/launcher-$pkg.bar"
    JOB="/pps/system/installer/upd/current/job.launcher.$pkg"
    print "action::install\npackage_location::/var/tmp/launcher-$pkg.bar\nextras::" > "$JOB"
    chmod 666 "$JOB"
    n=0
    while [ $n -lt 40 ]; do
        if grep -q "result::success" "$JOB" 2>/dev/null; then
            echo "ok $pkg" >> "$STATUS"
            break
        fi
        if grep -q "result::failure" "$JOB" 2>/dev/null; then
            echo "fail $pkg" >> "$STATUS"
            break
        fi
        sleep 1
        n=$((n + 1))
    done
done
