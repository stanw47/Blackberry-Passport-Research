#!/bin/sh
# a11_boot_hook_uninstall.sh - restore the stock player start script and
# remove the relay helpers.  Run as root.
set -e

PLAYER=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
SCRIPTS=$PLAYER/scripts
START=$SCRIPTS/start-android-core.sh
BACKUP=/var/rootdata/a11_backup

if [ -f "$BACKUP/start-android-core.sh" ]; then
    cp "$BACKUP/start-android-core.sh" "$START"
fi
rm -f "$SCRIPTS/a11_control_relay.sh" "$SCRIPTS/a11_on_demand.sh"
echo "A11 boot hook removed"
