#!/bin/sh
# a11_control_relay.sh - runs inside the stock sys.android player boundary
# (same uid/domain as the 4.3 player core).  Reads the shell's launch message
# from /pps/services/android/control and starts the single-process A11 player
# directly in this domain.  This replaces the 4.3 core; it never starts 4.3
# init/services/system_server and it does not use `on` (which has a different
# exec security domain).
LOG=/dev/shmem/a11_core_relay.log
export ANDROID_DATA=/data
export LD_LIBRARY_PATH=/system/lib:/proc/boot:/lib:/usr/lib:/lib/dll:/accounts/devuser/a11art/shim:/accounts/devuser/a11art/libs:/accounts/devuser/a11art/androidlibs:/accounts/devuser/a11art/syslib:/accounts/devuser/a11art/servlibs
export A11_APP_UID=${A11_APP_UID:-100111000}
export A11_APP_GID=${A11_APP_GID:-10011}
echo "=== relay start pid=$$" >> "$LOG"
while true; do
    cat /pps/services/android/control?wait 2>/dev/null | while IFS= read -r line; do
        echo "raw=$line" >> "$LOG"
        case "$line" in
            *android_uri*)
                v=${line#*android_uri}
                v=${v#*::}
                v=$(echo "$v")
                if [ -n "$v" ]; then
                    echo "$v" > /dev/shmem/a11_launch_uri
                    chmod 666 /dev/shmem/a11_launch_uri 2>/dev/null
                    pkg=${v#android://}
                    pkg=${pkg%%\?*}
                    pkg=${pkg%%/*}
                    echo "uri=$v pkg=$pkg" >> "$LOG"
                    if [ -n "$pkg" ]; then
                        /bin/sh /accounts/devuser/a11art/a11_prepare_data.sh \
                            "$pkg" "$A11_APP_UID" "$A11_APP_GID" >> "$LOG" 2>&1
                    fi
                    echo "start A11 for $v" >> "$LOG"
                    /bin/sh /accounts/devuser/a11art/a11_on_demand.sh \
                        >> "$LOG" 2>&1
                fi
                ;;
            *group_name*)
                v=${line#*group_name}
                v=${v#*::}
                v=$(echo "$v")
                if [ -n "$v" ]; then
                    echo "$v" > /dev/shmem/a11_group_name
                    chmod 666 /dev/shmem/a11_group_name 2>/dev/null
                    echo "group=$v" >> "$LOG"
                fi
                ;;
            *closeWindow*|*windowClose*)
                echo "close event: $line" >> "$LOG"
                /bin/sh /accounts/devuser/a11art/a11_stop_player.sh \
                    >> "$LOG" 2>&1
                ;;
        esac
    done
    sleep 1
done
