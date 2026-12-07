echo ROOT_TEST
uname -a
ls -ld /var/rootdata /var/addons /accounts/devuser 2>&1
ls -l /var/addons/kexecboot/init/start.sh 2>&1
cat /var/rootdata/kexecboot.log 2>&1 | sed -n '1,40p'
cat /var/rootdata/boot.android 2>&1
ls -l /dev/emmc/sd0* 2>&1
mount 2>&1 | grep -e sd -e sdcard
touch /var/rootdata/haret_marker
ls -l /var/rootdata/haret_marker
echo ROOT_DONE
exit 0
