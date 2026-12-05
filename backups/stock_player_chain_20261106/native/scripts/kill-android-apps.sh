#!/bin/sh
# Kill all Android application processes, but leave the Android Player system processes alone.

dir=`dirname $0`
kill -9 `$dir/ps-android-apps.sh | awk '{print $1}'`
