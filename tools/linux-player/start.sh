#!/bin/sh
# Guest auto-start: mount the app disk, then start Xorg + the Store UI.
# The QNX player owns guest control through the serial console; the old
# tail-based launchd/inputd helpers are retired.
mount -t proc proc /proc 2>/dev/null
mount -t sysfs sys /sys 2>/dev/null
if [ -b /dev/vdb ]; then
    mount /dev/vdb /usr 2>/dev/null
fi
mkdir -p /mnt /tmp/.X11-unix
mount -t 9p /dev/root /mnt 2>/dev/null
cp /mnt/xorg.conf /etc/X11/xorg.conf 2>/dev/null
export DISPLAY=:0
sh /mnt/startx.sh > /tmp/xorg.out 2>&1 &
sleep 8
sh /mnt/watchdog.sh > /tmp/watchdog.log 2>&1 &
sh /mnt/startui.sh > /tmp/ui.log 2>&1 &
exec sh
