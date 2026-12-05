#!/bin/sh
# a11_stop_player.sh - stop the A11 app player when the stock card closes.
cd /accounts/devuser/a11art || exit 1
slay -f -s 9 a11artprobe 2>/dev/null
slay -f -s 9 a11dispd 2>/dev/null
rm -f /dev/shmem/a11_launch_uri /dev/shmem/a11_group_name 2>/dev/null
echo STOPPED
