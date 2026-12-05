#!/bin/sh
# a11_boot_hook_install.sh - install the A11 on-demand relay as a reversible
# append to the stock player's start-android-core.sh.
#
# Run only after Gate 4 approval, as root:
#   /base/bin/__root < a11_boot_hook_install.sh
#
# The stock AutoRoot start chain is not replaced.  A backup is kept at
# /var/rootdata/a11_backup/start-android-core.sh and can be restored with
# a11_boot_hook_uninstall.sh.
set -e

PLAYER=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
SCRIPTS=$PLAYER/scripts
START=$SCRIPTS/start-android-core.sh
BACKUP=/var/rootdata/a11_backup
SRC=/accounts/devuser/a11art

mkdir -p "$BACKUP"
if [ ! -f "$BACKUP/start-android-core.sh" ]; then
    cp "$START" "$BACKUP/start-android-core.sh"
fi

cp "$SRC/control_relay.sh" "$SCRIPTS/a11_control_relay.sh"
cp "$SRC/a11_on_demand.sh" "$SCRIPTS/a11_on_demand.sh"
chown apps:10011 "$SCRIPTS/a11_control_relay.sh" "$SCRIPTS/a11_on_demand.sh" 2>/dev/null || true
chmod 755 "$SCRIPTS/a11_control_relay.sh" "$SCRIPTS/a11_on_demand.sh"

if ! /usr/bin/grep -q 'A11 container relay' "$START"; then
    cat >> "$START" <<'EOF'

# A11 container relay (managed by a11_boot_hook_install.sh)
_sd=`dirname "$0"`
if [ -x "$_sd/a11_control_relay.sh" ]; then
    "$_sd/a11_control_relay.sh" &
fi
EOF
fi
echo "A11 boot hook installed"
