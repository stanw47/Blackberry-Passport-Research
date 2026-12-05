#!/bin/sh
# Start some components of the Android Player.
# This script is intended for use within the Android Player, *not* from a root shell!

# return an error on any failure
set -e

if [ x$1 != x ]; then
  appdir=$1
else
  appdir=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
fi

# Prefix /system/bin to the PATH, so that the following commands are
# picked from android build instead of qnx path.
export PATH=/system/bin:/proc/boot:/bin:/usr/bin:/sbin:/usr/sbin:/qnx6/bin:/qnx6/usr/bin:/qnx6/sbin:/qnx6/usr/sbin
export LD_LIBRARY_PATH=/system/lib:/proc/boot:/lib:/usr/lib:/lib/dll
export ANDROID_PLAYER_HOME=$appdir

# Start low memory killer
lowmemorykiller &
waitfor /dev/android/lowmemorykiller 20

# Start Android resource manager
android_resmgr &
waitfor /data 20

# Start epolld
epolld &
waitfor /dev/android/epoll 20

# Start logd
logd &
waitfor /dev/log/main 20
waitfor /dev/log/system 20

# Start binder
binder &
waitfor /dev/binder 20

# Start the shrimp process.  We don't wait for shrimp to do anything, so we
# won't return an error if it fails.  This is fine, it's not critical to the
# system's operation.
export LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll
shrimp &
