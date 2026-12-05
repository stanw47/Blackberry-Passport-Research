#!/bin/sh
scripts_dir=`dirname $0`
apps=`pidin -F "%a %n %A" | grep "system/bin" | grep -v grep |awk '{print $1":"$3}'`
echo ------------------------------------------------------------------
echo "pid           oom_adj     app_name"
echo ------------------------------------------------------------------
for i in $apps 
do
   pid=`echo $i | awk -F: '{print $1}'`
   app=`echo $i | awk -F: '{print $2}'`
   if [ -r /proc/$pid/oom_adj ]; then
       echo -n "$pid        `cat /proc/$pid/oom_adj`         $app"
       echo
   fi
done

