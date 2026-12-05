#!/bin/sh
# Start the A11 runtime as devuser.  Safe to run repeatedly: a lock prevents
# concurrent starts and the pidin checks prevent duplicate runtimes.
cd /accounts/devuser/a11art || exit 1
mkdir -p root/app incoming
LOCK=/accounts/devuser/a11art/a11_boot.lock
if ! mkdir "$LOCK" 2>/dev/null; then
    exit 0
fi
trap 'rm -rf "$LOCK" 2>/dev/null' EXIT
if ! pidin ar 2>/dev/null | grep a11dispd | grep -v grep >/dev/null; then
    (A11_HEADLESS=1 ./a11dispd > a11dispd.log 2>&1 &)
    sleep 2
fi
if ! pidin ar 2>/dev/null | grep a11artprobe | grep -v grep >/dev/null; then
    (A11_REG_ASSETS=1 sh run_zygote.sh zygote > zy_boot.txt 2>&1 &)
fi
if ! pidin ar 2>/dev/null | grep a11_incoming | grep -v grep >/dev/null; then
    (./a11_incoming.sh > a11_incoming.log 2>&1 &)
fi
exit 0
