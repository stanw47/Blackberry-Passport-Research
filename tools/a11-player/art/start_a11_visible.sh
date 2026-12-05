#!/bin/sh
# start_a11_visible.sh - temporary visible bench start for the A11 runtime.
# Runs entirely as devuser from /accounts/devuser/a11art; does not touch the
# stock player, its scripts, or the QNX services.
cd /accounts/devuser/a11art || exit 1
if ! /bin/pidin ar 2>/dev/null | /usr/bin/grep a11dispd | /usr/bin/grep -v grep >/dev/null; then
    (A11_ZORDER=2000 ./a11dispd > a11dispd.log 2>&1 &)
    sleep 2
fi
A11_EXTRA="-Xint;-Xmx64m;-Xss512k;-Xverify:none"
export A11_EXTRA
A11_REG_ASSETS=1
A11_LAUNCH_DELAY=0
export A11_REG_ASSETS A11_LAUNCH_DELAY
(sh run_zygote.sh zygote > zy_boot.txt 2>&1 &)
exit 0
