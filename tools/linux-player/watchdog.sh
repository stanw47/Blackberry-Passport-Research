#!/bin/sh
# Copy volatile guest logs to the 9P share every second so the QNX side can
# see what happened even if Xorg or the shell wedges.
while true; do
    cp /tmp/xorg.log /mnt/xorg-live.log 2>/dev/null
    cp /tmp/xorg.out /mnt/xorg-out-live.log 2>/dev/null
    cp /tmp/twm.log /mnt/twm-live.log 2>/dev/null
    cp /tmp/ui.log /mnt/ui-live.log 2>/dev/null
    cp /tmp/appmode.log /mnt/appmode-live.log 2>/dev/null
    cp /tmp/app.log /mnt/app-live.log 2>/dev/null
    ps > /mnt/ps-live.txt 2>/dev/null
    date > /mnt/heartbeat.txt 2>/dev/null
    sleep 1
done
