#!/usr/bin/env python3
"""Start the A11 control relay as an inline root shell command.

The AutoRoot pathtrust refuses to execute our script files (even from the
player scripts directory), but inline `on -d /bin/sh -c` works.  The relay
reads the stock player control object, mirrors android_uri/group_name into
/dev/shmem and the A11 data dir, stops only the 4.3 core, and starts A11 via
a11_on_demand.sh as devuser.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bb  # noqa: E402

RELAY = (
    'echo "relay start" > /dev/shmem/a11_control_relay.log; '
    'while true; do cat /pps/services/android/control?wait 2>/dev/null | '
    'while IFS= read -r line; do '
    'echo "raw=$line" >> /dev/shmem/a11_control_relay.log; '
    'case "$line" in '
    '*android_uri*) '
    'v=${line#*android_uri}; v=${v#*::}; v=${v#*=}; '
    'v=$(printf "%s" "$v" | /usr/bin/tr -d "\\r"); '
    'if [ -n "$v" ]; then '
    'echo "$v" > /dev/shmem/a11_launch_uri; '
    'echo "$v" > /accounts/devuser/a11art/root/data/a11_launch_uri; '
    'chmod 666 /dev/shmem/a11_launch_uri '
    '/accounts/devuser/a11art/root/data/a11_launch_uri; '
    'echo "uri=$v" >> /dev/shmem/a11_control_relay.log; '
    'case "$v" in '
    'android://__*) ;; '
    'android://*) '
    'if ! /bin/pidin ar 2>/dev/null | /usr/bin/grep a11artprobe | '
    '/usr/bin/grep -v grep >/dev/null; then '
    'echo "start A11 for $v" >> /dev/shmem/a11_control_relay.log; '
    'if [ -e /dev/android/lowmemorykiller ]; then '
    'echo shrink:-16 > /dev/android/lowmemorykiller; sleep 4; fi; '
    '/bin/on -d -u 100 /bin/sh '
    '/accounts/devuser/a11art/a11_on_demand.sh; '
    'fi ;; esac; fi ;; '
    '*group_name*) '
    'v=${line#*group_name}; v=${v#*::}; v=${v#*=}; '
    'v=$(printf "%s" "$v" | /usr/bin/tr -d "\\r"); '
    'if [ -n "$v" ]; then '
    'echo "$v" > /dev/shmem/a11_group_name; '
    'chmod 666 /dev/shmem/a11_group_name; '
    'echo "group=$v" >> /dev/shmem/a11_control_relay.log; '
    'fi ;; esac; done; sleep 1; done'
)


def start_relay(c):
    cmd = "on -d /bin/sh -c '%s'; sleep 2; " % RELAY
    cmd += ("cat /dev/shmem/a11_control_relay.log 2>&1; "
            "echo RELAY_STARTED")
    return bb.root(c, cmd, timeout=60)


def main():
    c = bb.connect()
    try:
        print(start_relay(c))
    finally:
        c.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
