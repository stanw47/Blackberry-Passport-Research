#!/bin/sh
# Guest app-mode: Xorg is already running; start only the app requested by
# the active shell card.  The Store Tk is started only for app=store.
# /mnt/app.cmd is written by the QNX player from the shell request:
#   app=<pkg>
#   cmd=<command>
#   term=0|1
export DISPLAY=:0
export PATH=/mnt:/usr/bin:/bin:/usr/sbin:/sbin
export HOME=/root
export XDG_CACHE_HOME=/root/.cache
last=""

# Guest setup that must happen before any Xft client starts.  The bitmap
# misc directory wedges fontconfig on this image; the Store/xterm use DejaVu.
# It must live outside /usr/share/fonts or fontconfig still scans it.
mkdir -p /dev/pts /root/.cache/fontconfig
mount -t devpts devpts /dev/pts 2>/dev/null
if [ -d /usr/share/fonts/misc ] || [ -d /usr/share/fonts/misc.off ]; then
    mkdir -p /usr/share/fonts-disabled
    [ -d /usr/share/fonts/misc ] && \
        mv /usr/share/fonts/misc /usr/share/fonts-disabled/misc
    [ -d /usr/share/fonts/misc.off ] && \
        mv /usr/share/fonts/misc.off /usr/share/fonts-disabled/misc.off
    rm -rf /var/cache/fontconfig /.cache/fontconfig /root/.cache/fontconfig
    mkdir -p /root/.cache/fontconfig
fi

# One app-mode loop only, even if a boot script or manual start races.
PIDFILE=/tmp/app-mode.pid
if [ -f "$PIDFILE" ]; then
    p=$(cat "$PIDFILE" 2>/dev/null)
    if [ -n "$p" ] && [ "$p" != "$$" ] && kill -0 "$p" 2>/dev/null; then
        exit 0
    fi
fi
echo $$ > "$PIDFILE"
trap 'rm -f "$PIDFILE"' EXIT

# app.cmd values are player-written one-line fields, not shell assignments:
#   app=aircrack-ng
#   cmd=aircrack-ng --help
#   term=1
val() {
    sed -n "s/^$1=//p" /mnt/app.cmd 2>/dev/null | tail -n 1
}

while true; do
    app=$(val app)
    cmd=$(val cmd)
    term=$(val term)
    [ -n "$term" ] || term=0
    key="$app|$cmd|$term"
    if [ "$key" != "$last" ]; then
        last="$key"
        if [ -f /tmp/current-app.pid ]; then
            kill "$(cat /tmp/current-app.pid)" 2>/dev/null
            rm -f /tmp/current-app.pid
        fi
        killall wish 2>/dev/null
        pkill xterm 2>/dev/null
        if [ "$app" = "store" ]; then
            sh /mnt/startui.sh > /tmp/ui.log 2>&1 &
        elif [ -n "$cmd" ]; then
            if [ "$term" = "1" ]; then
                /usr/bin/xterm -fa "DejaVu Sans Mono" -fs 12 \
                    -geometry 70x36+0+0 -T "$app" \
                    -e /bin/sh -c "$cmd; echo; echo 'CLI terminal - type exit to close'; exec /bin/sh" \
                    >/tmp/app.log 2>&1 &
                echo $! > /tmp/current-app.pid
            else
                sh -c "DISPLAY=:0 $cmd </dev/null >/tmp/app.log 2>&1 & echo \$! > /tmp/current-app.pid"
            fi
            (
                sleep 1
                n=0
                while [ $n -lt 300 ]; do
                    wid=$(timeout 3 xdotool search --onlyvisible --name '.' 2>/dev/null | tail -n 1)
                    if [ -n "$wid" ]; then
                        timeout 3 xdotool windowmove "$wid" 0 0 2>/dev/null
                        timeout 3 xdotool windowsize "$wid" 719 719 2>/dev/null
                        sleep 1
                        timeout 3 xdotool windowsize "$wid" 720 720 2>/dev/null
                        timeout 3 xdotool windowraise "$wid" 2>/dev/null
                        break
                    fi
                    sleep 1
                    n=$((n+1))
                done
            ) &
        fi
    fi
    sleep 1
done
