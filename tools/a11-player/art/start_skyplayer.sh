#!/bin/sh
# start_skyplayer.sh - first single-process A11 app-player test.
# No system_server, no zygote, no A11Home.
cd /accounts/devuser/a11art || exit 1
slay -f -s 9 a11artprobe 2>/dev/null
slay -f -s 9 a11dispd 2>/dev/null
sleep 2
rm -f a11dispd.log zy_boot.txt
(A11_ZORDER=2000 ./a11dispd > a11dispd.log 2>&1 &)
sleep 2
A11_PLAYER=1
A11_EXTRA="-Xint;-Xmx64m;-Xss512k;-Xverify:none"
A11_REG_ASSETS=1
A11_LAUNCH_DELAY=0
A11_TRACE_MAIN=1
export A11_PLAYER A11_EXTRA A11_REG_ASSETS A11_LAUNCH_DELAY A11_TRACE_MAIN
(sh run_zygote.sh player > zy_boot.txt 2>&1 &)
echo STARTED
