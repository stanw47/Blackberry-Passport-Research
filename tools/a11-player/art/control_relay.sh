#!/bin/sh
# control_relay.sh - run as root (AutoRoot channel).
#
# The stock Android player owns /pps/services/android/control.  A11 runs as
# devuser and cannot open it (errno 13).  This relay reads the stock object and
# mirrors the two launch fields into /dev/shmem, where a11dispd/A11Bridge can
# consume them without the android_player capability.
#
# The relay is intentionally a normal loop so it can be started from the root
# channel with: on -d /bin/sh /accounts/devuser/a11art/control_relay.sh
LOG=/dev/shmem/a11_control_relay.log
echo "relay start $(date)" >> "$LOG"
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
                    echo "$v" > /accounts/devuser/a11art/root/data/a11_launch_uri
                    chmod 666 /accounts/devuser/a11art/root/data/a11_launch_uri 2>/dev/null
                    echo "uri=$v" >> "$LOG"
                    case "$v" in
                        android://__*)
                            ;;
                        android://*)
                            if ! /bin/pidin ar 2>/dev/null |
                                 /usr/bin/grep a11artprobe |
                                 /usr/bin/grep -v grep >/dev/null; then
                                echo "start A11 for $v" >> "$LOG"
                                if [ -e /dev/android/lowmemorykiller ]; then
                                    echo shrink:-16 > /dev/android/lowmemorykiller
                                    sleep 4
                                fi
                                /bin/on -d -u 100 /bin/sh \
                                    /accounts/devuser/a11art/a11_on_demand.sh
                            fi
                            ;;
                    esac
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
        esac
    done
    sleep 1
done
