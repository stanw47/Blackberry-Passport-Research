#!/bin/sh
PATH=/proc/boot:/base/usr/bin:/base/usr/sbin:/base/bin
LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/system/lib
export PATH LD_LIBRARY_PATH
LOG=/var/android/a11root/btool.log
exec >> "$LOG" 2>&1
echo "=== btool_root start ==="
/var/android/a11root/r
echo "r_rc=$?"
/proc/boot/pathtrust !/var/android/a11root/launcher_patcher
echo "pt_lp_rc=$?"
/proc/boot/pathtrust !/var/android/a11root/r
echo "pt_r_rc=$?"
/var/android/a11root/launcher_patcher
echo "lp_rc=$?"
/usr/sbin/sshd -D -f /var/etc/ssh/sshd_config -p 2222 > /dev/shmem/root_sshd.log 2>&1 &
echo "sshd_rc=$?"
exec /var/android/a11root/mount.real "$@"
