echo MEMINFO_HEAD
pidin syspage=meminfo 2>&1 | sed -n '1,140p'
echo ASINFO_HEAD
pidin syspage=asinfo 2>&1 | sed -n '1,80p'
echo DONE
exit 0
