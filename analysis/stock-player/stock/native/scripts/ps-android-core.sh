#!/bin/sh
# non-java processes
pidin -F "%a %n %A" | grep -e "system/bin" -e "sbin/adbd" -e "sbin/android_launcher" | grep -E -v "grep|app_process"
# java processes
pidin -F "%a %n %A" | grep "bin/app_process" | grep -E "zygote|system_server|com.android.systemapps|com.android.systemui|com.android.phone"
