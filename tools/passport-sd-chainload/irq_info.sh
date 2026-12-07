echo IRQ_INFO
pidin irq 2>&1 | sed -n '1,140p'
echo ---proc_interrupts---
cat /proc/interrupts 2>&1 | sed -n '1,80p'
echo ---emmc---
ls -l /dev/emmc 2>&1 | sed -n '1,60p'
echo ---removable---
ls -ld /accounts/1000/removable /accounts/1000/removable/sdcard 2>&1
echo ---procs---
pidin ar 2>&1 | grep -e procnto -e qconn -e sshd -e devb -e sdcard -e emmc | sed -n '1,40p'
echo ---script---
cat /proc/boot/.script 2>&1 | grep -i -e timer -e clock -e gic -e emmc -e sd | sed -n '1,80p'
echo IRQ_DONE
exit 0
