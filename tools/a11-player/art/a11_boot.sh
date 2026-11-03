#!/bin/sh
# Start the A11 runtime as devuser.  Safe to run repeatedly.
cd /accounts/devuser/a11art || exit 1
mkdir -p root/app incoming
if ! pidin ar 2>/dev/null | grep a11dispd | grep -v grep >/dev/null; then
    (A11_HEADLESS=1 ./a11dispd > a11dispd.log 2>&1 &)
    sleep 2
fi
if ! pidin ar 2>/dev/null | grep a11artprobe | grep -v grep >/dev/null; then
    (A11_REG_ASSETS=1 sh run_zygote.sh zygote > zy_boot.txt 2>&1 &)
fi
# Watch the drag/drop folder.
if ! pidin ar 2>/dev/null | grep a11_incoming | grep -v grep >/dev/null; then
    (./a11_incoming.sh > a11_incoming.log 2>&1 &)
fi
exit 0
