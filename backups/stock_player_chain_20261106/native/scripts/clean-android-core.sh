#!/bin/sh
# Kill and reset the Android player to its initial untouched state.

program=$0
scripts_dir=`dirname $program`

clean_android_core () {
  $scripts_dir/kill-android-core.sh
  rm -rf /accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
  rm -rf /accounts/1000/shared/misc/android
  rm -f /tmp/android_core_started_by_player
  rm -f /pps/services/android/status
}

# Force launcher to invalidate its cache
touch /apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/META-INF/MANIFEST.MF

# Run multiple times to clear out the data directories completely
clean_android_core
clean_android_core
clean_android_core
