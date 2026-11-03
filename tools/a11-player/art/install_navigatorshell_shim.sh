#!/bin/sh
# Install the reversible navigatorshell logging shim.
# Run as root via /base/bin/__root.  The original shell is saved as
# navigatorshell.real and is exec'd by the shim, so the stock 4.3 path keeps
# working while we capture the android:// handoff.
S=/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native
SHIM=/accounts/devuser/a11art/navigatorshell_shim
REAL="$S/navigatorshell"
BACKUP="$S/navigatorshell.real"

if [ ! -x "$SHIM" ]; then
    echo "missing shim: $SHIM"
    exit 1
fi
if [ ! -f "$REAL" ]; then
    echo "missing stock shell: $REAL"
    exit 1
fi
if [ ! -f "$BACKUP" ]; then
    cp -p "$REAL" "$BACKUP" || exit 1
    echo "backed up: $BACKUP"
fi
cp "$SHIM" "$REAL" || exit 1
chown apps:10012 "$REAL"
chmod 755 "$REAL"
if [ -f /dev/shmem/a11_navigatorshell.log ]; then
    chmod 666 /dev/shmem/a11_navigatorshell.log
fi
echo "installed shim:"
ls -l "$REAL" "$BACKUP"
