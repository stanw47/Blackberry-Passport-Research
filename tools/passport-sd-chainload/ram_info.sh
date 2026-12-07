echo SYSPAGE_ALL
pidin syspage 2>&1 | sed -n '1,80p'
echo SYSPAGE_MEMINFO
pidin syspage=meminfo 2>&1 | sed -n '1,120p'
echo SYSPAGE_ASINFO
pidin syspage=asinfo 2>&1 | sed -n '1,120p'
echo SYSPAGE_HWINFO
pidin syspage=hwinfo 2>&1 | sed -n '1,120p'
echo SYSPAGE_MISC
pidin syspage=misc 2>&1 | sed -n '1,120p'
echo MEMINFO
cat /proc/meminfo 2>&1 | sed -n '1,40p'
echo SHOWMEM
showmem -i 2>&1 | sed -n '1,60p'
echo DONE
exit 0
