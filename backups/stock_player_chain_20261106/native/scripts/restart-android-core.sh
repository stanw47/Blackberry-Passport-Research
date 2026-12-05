#!/bin/sh
# Restart Android Player components if they have died.
# This script is intended for use within the Android Player, *not* from a root shell!

program=$0
scripts_dir=`dirname $program`
android_core_started_by_player=/tmp/android_core_started_by_player

restart_android_core () {
  $scripts_dir/kill-android-core.sh
  # return an error if we fail to start Android Player
  set -e
  $scripts_dir/start-android-core.sh
  set +e
}

##
# @param android_core_apps_running($1) list of android core apps running
# @param app($2) name of the app to check if it is running
#
# @return 1 if the app is in the running list and 0 otherwise
##
is_core_app_running() {
  android_core_apps_running=$1
  app=$2
  for a in $android_core_apps_running
  do
    _running=`echo $a|grep $app`
    if [ x$_running = x ]; then
       continue
    else
       echo $app is running
       return 1
    fi
  done
  echo $app is not running
  return 0
}

##
# Checks if android core apps are running or not
#
# @return 1 if the core apps are running and 0 otherwise
##
is_android_core_running () {
  android_core_apps=`pidin -F "%a %n %A" | grep "system/bin" | grep -v grep | grep -v system_server| awk '{print $2}'`
  # we only check if "binder" and "init" are running, since the rest of the
  # apps are spawned by "init", so we dont have to worry about them, since
  # their lifecycle is controlled by init
  #echo $android_core_apps
  is_core_app_running "$android_core_apps" "binder"
  binder_running=$?
  is_core_app_running "$android_core_apps" "init"
  init_running=$?
  is_core_app_running "$android_core_apps" "lowmemorykiller"
  lowmemorykiller_running=$?
  if [ $binder_running = 1 -a $init_running = 1 -a $lowmemorykiller_running = 1 ]; then 
     return 1
  else
     return 0
  fi
}
# check if the android core apps were started by the android player.
if [ -f $android_core_started_by_player ]; then
  # the android core services were started by the android player, now check
  # to see if the core apps are running, if they are not running restart
  is_android_core_running
  ret=$?
  if [ $ret = 0 ]; then
    restart_android_core
  else
    echo restart of android core not needed
  fi
else
  # kill the core apps and start them. This is needed for the images to show
  # up in network apps.
  echo first invocation of restart android core
  restart_android_core
  touch $android_core_started_by_player
fi
