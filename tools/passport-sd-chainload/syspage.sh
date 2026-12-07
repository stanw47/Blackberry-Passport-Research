echo SYSPAGE_Qtime
pidin syspage=qtime 2>&1 | sed -n '1,80p'
echo SYSPAGE_INT
pidin syspage=interrupt 2>&1 | sed -n '1,80p'
echo SYSPAGE_DONE
exit 0
