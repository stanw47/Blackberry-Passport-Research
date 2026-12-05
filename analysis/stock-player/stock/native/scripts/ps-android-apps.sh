#!/bin/sh
pidin -F "%a %n %A" | grep "bin/app_process" | grep -v -E 'zygote|grep|system_server|com.android.systemapps|com.android.systemui|com.android.phone'
