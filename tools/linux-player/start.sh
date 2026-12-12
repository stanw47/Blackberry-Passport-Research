#!/bin/sh
# Guest auto-start: mount the app disk, PTYs, then Xorg + app-mode.
# The Store Tk and app are started only when the active shell asks for them.
mount -t proc proc /proc 2>/dev/null
mount -t sysfs sys /sys 2>/dev/null
mkdir -p /dev/pts
mount -t devpts devpts /dev/pts 2>/dev/null
if [ -b /dev/vdb ]; then
    mount /dev/vdb /usr 2>/dev/null
fi
# The bitmap misc font directory makes fontconfig scan hang in this guest;
# keep the DejaVu/Xft fonts the Store and xterm actually use.  Keep it
# outside /usr/share/fonts so fontconfig does not find it again.
if [ -d /usr/share/fonts/misc ] || [ -d /usr/share/fonts/misc.off ]; then
    mkdir -p /usr/share/fonts-disabled
    [ -d /usr/share/fonts/misc ] && \
        mv /usr/share/fonts/misc /usr/share/fonts-disabled/misc
    [ -d /usr/share/fonts/misc.off ] && \
        mv /usr/share/fonts/misc.off /usr/share/fonts-disabled/misc.off
    rm -rf /var/cache/fontconfig /.cache/fontconfig /root/.cache/fontconfig
fi
mkdir -p /mnt /tmp/.X11-unix
mount -t 9p /dev/root /mnt 2>/dev/null
cp /mnt/xorg.conf /etc/X11/xorg.conf 2>/dev/null
rm -f /tmp/app-mode.pid
export DISPLAY=:0
sh /mnt/startx.sh > /tmp/xorg.out 2>&1 &
sleep 8
sh /mnt/watchdog.sh > /tmp/watchdog.log 2>&1 &
sh /mnt/app-mode.sh > /tmp/appmode.log 2>&1 &
exec sh
