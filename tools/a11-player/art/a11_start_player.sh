#!/bin/sh
# a11_start_player.sh - start one single-process A11 app player.
# The launch URI is already in /dev/shmem/a11_launch_uri.
# Runs in the stock player domain (android_root).  The display/input daemon
# stays in this domain like the stock player's window owner.  The ART app
# child must run as root: QNX/BB10 denies /data traversal to every non-root
# uid on this device, so a uid drop makes ContextImpl.getDataDir fail.
cd /accounts/devuser/a11art || exit 1
slay -f -s 9 a11artprobe 2>/dev/null
slay -f -s 9 a11dispd 2>/dev/null
sleep 2
rm -f a11dispd.log zy_boot.txt a11_native_handles a11_java_vm
export ANDROID_DATA=/data
# Never put 4.3's /system/lib on the A11 search path: its old libandroid.so
# fails indirect relocation inside the A11 loader.
export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/stubs:/accounts/devuser/a11art/libs:/accounts/devuser/a11art/androidlibs:/accounts/devuser/a11art/syslib:/accounts/devuser/a11art/servlibs:/proc/boot:/lib:/usr/lib:/lib/dll
A11BIN=${A11BIN:-/accounts/devuser/a11art}
A11_PROBE=${A11_PROBE:-$A11BIN/a11artprobe}
export A11BIN A11_PROBE
# Player mode creates the stock player window/group; the shell card supplies
# the visible window and pulls frames over 4471.
(A11_PLAYER=1 A11_ZORDER=30000 A11_HEADLESS=${A11_HEADLESS:-0} "$A11BIN/a11dispd" > a11dispd.log 2>&1 &)
sleep 2
A11_PLAYER=1
A11_EXTRA="-Xint;-Xmx64m;-Xss512k;-Xverify:none"
A11_REG_ASSETS=1
A11_LAUNCH_DELAY=0
A11_TRACE_MAIN=0
export A11_PLAYER A11_EXTRA A11_REG_ASSETS A11_LAUNCH_DELAY A11_TRACE_MAIN
# a11run needs real privilege for setgid/setuid; __root provides it.  The
# wrapper itself re-execs a11run 0 0 because the A11 runtime must be root.
if [ -x "$A11BIN/start_probe_root.sh" ]; then
    (/base/bin/__root < "$A11BIN/start_probe_root.sh" > zy_boot.txt 2>&1 &)
else
    (sh run_zygote.sh player > zy_boot.txt 2>&1 &)
fi
echo STARTED
