#!/bin/sh
# Gate 2 safety + boot watchdog.  Stops only A11.  It never touches stock.
cd /accounts/devuser/a11art || exit 1
if ! mkdir guard.lock 2>/dev/null; then
    exit 0
fi
trap 'rmdir guard.lock 2>/dev/null' 0
log=a11_guard.log
echo "$(date) boot guard start" >> "$log"

stop_a11()
{
    slay -f -s 9 a11artprobe a11dispd system_server zygote 2>/dev/null
}

trim_optional()
{
    slay -f -s 9 com.android.networkstack.process android.ext.services com.android.permissioncontroller 2>/dev/null
    echo "$(date) trim optional" >> "$log"
}

# Fixed-time optional-app trims.  PermissionController stays alive because
# SkyTube may request legacy storage permission during first run.
(
    sleep 75; trim_optional
    sleep 30; trim_optional
    sleep 30; trim_optional
    sleep 45; trim_optional
    sleep 60; trim_optional
) &

# If Home never appears, release the device after 8 minutes.
(
    sleep 480
    if ! /usr/bin/grep -q 'A11HOME onCreate' zy_boot.txt 2>/dev/null; then
        stop_a11
        echo "$(date) timer: no Home after 8m, stopped A11" >> "$log"
    fi
) &

# Absolute safety net.
(
    sleep 1800
    stop_a11
    echo "$(date) timer: absolute 30m, stopped A11" >> "$log"
) &

# Low-memory check.
ticks=0
while true; do
    ticks=$((ticks + 1))
    free=$(pidin info 2>/dev/null | awk -F'FreeMem:' '/FreeMem:/{split($2,a,"MB"); print a[1]}')
    if [ $((ticks % 2)) -eq 0 ]; then
        echo "$(date) tick free=${free}MB" >> "$log"
    fi
    if [ -n "$free" ] && [ "$free" -lt 15 ]; then
        stop_a11
        echo "$(date) low free=${free}MB, stopped A11" >> "$log"
        exit 0
    fi
    sleep 15
done

