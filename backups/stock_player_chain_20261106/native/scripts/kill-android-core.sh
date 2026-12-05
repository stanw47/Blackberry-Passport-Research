#!/bin/sh
# Kill all Android Player processes.

pid=`pidin -F "%a %n %A" | grep -E "system/bin|adbd" | grep -v -E 'grep|shrimp' | awk '{print $1}'`
if [ "x$pid" = x ]; then
  echo "No android core processes running"
else
  slay init
  sleep 2
  kill -9 $pid 2> /dev/null
  echo Killed Android processes : $pid
fi
