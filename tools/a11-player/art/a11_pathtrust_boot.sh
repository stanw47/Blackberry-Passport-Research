#!/bin/sh
# AutoRoot v4 boot addon for the A11 player.
# Runs as root before the player app starts:
#  - deploy the in-tree A11 core and the short launcher entry script,
#  - mark every A11 executable/library trusted AFTER its final write,
#  - create the lmk node and keep the PPS objects writable.
LOG=/var/rootdata/a11_pathtrust.log
P=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
A=/accounts/devuser/a11art

echo "=== a11 boot addon $(date) ===" >> "$LOG" 2>/dev/null

i=0
while [ ! -d "$P/scripts" ] && [ $i -lt 60 ]; do
    sleep 1
    i=`expr $i + 1`
done

# Deploy the current in-tree core and entry scripts from the payload.
if [ -f "$A/a11core" ]; then
    cp -f "$A/a11core" "$P/scripts/a11core" 2>>"$LOG"
    chown apps:apps "$P/scripts/a11core" 2>>"$LOG"
    chmod 755 "$P/scripts/a11core" 2>>"$LOG"
    /proc/boot/pathtrust "!$P/scripts/a11core" 2>>"$LOG"
fi
# Keep the stock start script and supervisor so AutoRoot's Android bootstrap
# (and therefore root) works on every boot.  A11 is launched later from the
# player domain without touching these files.
if [ -f /var/rootdata/a11_backup/start.stock.tracebase ]; then
    cp -f /var/rootdata/a11_backup/start.stock.tracebase "$P/scripts/start-android-core.sh" 2>>"$LOG"
    chown apps:apps "$P/scripts/start-android-core.sh" 2>>"$LOG"
    chmod 755 "$P/scripts/start-android-core.sh" 2>>"$LOG"
fi
if [ -f /var/rootdata/a11_backup/wrapper.stock.tracebase ]; then
    cp -f /var/rootdata/a11_backup/wrapper.stock.tracebase "$P/scripts/restart-android-core-wrapper.sh" 2>>"$LOG"
    chown apps:10011 "$P/scripts/restart-android-core-wrapper.sh" 2>>"$LOG"
    chmod 755 "$P/scripts/restart-android-core-wrapper.sh" 2>>"$LOG"
fi
touch "$P/../META-INF/MANIFEST.MF" 2>/dev/null

# Payload executables and shared libraries: trust after final write.
for f in a11core a11run a11dispd a11artprobe a11id a11shell ldqnx.so.2; do
    [ -f "$A/$f" ] && /proc/boot/pathtrust "!$A/$f" 2>>"$LOG"
done
for d in shim libs androidlibs syslib servlibs stubs apexroot; do
    [ -d "$A/$d" ] || continue
    find "$A/$d" -type f -name '*.so*' | while read f; do
        /proc/boot/pathtrust "!$f" 2>>"$LOG"
    done
done

# The shell's waitForAP checks this node; keep a persistent object.
mkdir -p /dev/android 2>/dev/null
[ -e /dev/android/lowmemorykiller ] || touch /dev/android/lowmemorykiller 2>/dev/null
chmod 666 /dev/android/lowmemorykiller 2>/dev/null

# Keep the stock-created PPS objects writable by the app uid.
(
    n=0
    while [ $n -lt 600 ]; do
        [ -e /pps/services/android/control ] && chmod 666 /pps/services/android/control 2>/dev/null
        [ -e /pps/services/android/status ] && chmod 666 /pps/services/android/status 2>/dev/null
        [ -e /dev/shmem/a11_launch_uri ] && chmod 666 /dev/shmem/a11_launch_uri 2>/dev/null
        [ -e /dev/shmem/a11_group_name ] && chmod 666 /dev/shmem/a11_group_name 2>/dev/null
        sleep 1
        n=`expr $n + 1`
    done
) &
chmod 666 /dev/shmem/a11_launch_uri /dev/shmem/a11_group_name 2>/dev/null

echo "mark rc=$?" >> "$LOG" 2>/dev/null
/proc/boot/pathtrust -t "$P/scripts/a11core" >> "$LOG" 2>/dev/null
echo "=== a11 boot addon done $(date) ===" >> "$LOG" 2>/dev/null
