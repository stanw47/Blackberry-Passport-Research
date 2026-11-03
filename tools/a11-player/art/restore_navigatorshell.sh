#!/bin/sh
# Restore the original navigatorshell and remove the shim.
# Run as root via /base/bin/__root.
S=/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native
REAL="$S/navigatorshell"
BACKUP="$S/navigatorshell.real"

if [ ! -f "$BACKUP" ]; then
    echo "no backup at $BACKUP"
    exit 1
fi
cp -p "$BACKUP" "$REAL" || exit 1
chown apps:10012 "$REAL"
chmod 555 "$REAL"
rm -f "$BACKUP"
echo "restored:"
ls -l "$REAL"
