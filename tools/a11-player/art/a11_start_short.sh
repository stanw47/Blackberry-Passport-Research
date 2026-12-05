#!/bin/sh
# A11 entry for the stock android_launcher.  Start the in-tree A11 core in
# the background and return immediately: the launcher then execs the stock
# init, which creates the Android PPS objects the shell and A11 need.
set -e
if [ x$1 != x ]; then
    appdir=$1
else
    appdir=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
fi
export PATH=/system/bin:/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin
export LD_LIBRARY_PATH=/system/lib:/proc/boot:/lib:/usr/lib:/lib/dll
export ANDROID_PLAYER_HOME=$appdir

if [ -x "$appdir/scripts/a11core" ]; then
    echo "a11 short handoff pid=$$ appdir=$appdir" >> /dev/shmem/a11_start_uid.log
    "$appdir/scripts/a11core" >> /dev/shmem/a11_core_direct.log 2>&1 &
    echo "a11core pid=$!" >> /dev/shmem/a11_start_uid.log
fi
exit 0
