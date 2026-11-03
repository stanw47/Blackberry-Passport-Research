#!/bin/sh
# Keep the 4.3 Android runtime down while leaving the BB10 Android app
# metadata/resource manager alive.  Runs as root, detached by `on -d`.
while true; do
    /bin/slay -f -s 9 zygote 2>/dev/null
    /bin/slay -f -s 9 system_server 2>/dev/null
    /bin/slay -f -s 9 com.android.systemapps 2>/dev/null
    sleep 2
done
