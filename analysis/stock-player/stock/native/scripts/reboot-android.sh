#!/bin/sh
export PATH=/sbin:/bin:/usr/bin

##Kill System Server and other android "apps"
echo shrink:-16 > /dev/android/lowmemorykiller

##Kill other daemons. 
echo shrink:-20 > /dev/android/lowmemorykiller
sleep 5
echo msg::invoke\\ndat::android://__focus__ > /pps/services/navigator/control
