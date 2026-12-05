#!/bin/sh
# a11_prepare_data.sh <pkg> [uid] [gid]
# Create the real Android data tree for a staged app, like installd does:
#   /data/data/<pkg>          owned by the runtime uid, mode 771
#   /data/app-lib/<pkg>       native libraries
#   /data/data/<pkg>/lib      symlink to /data/app-lib/<pkg>
# Runs in the player domain (android_root) before the app runtime starts.
pkg=$1
uid=${2:-100111000}
gid=${3:-10011}
[ -n "$pkg" ] || { echo "usage: a11_prepare_data.sh <pkg> [uid] [gid]"; exit 2; }

D=/data/data/$pkg
for s in "" files cache databases shared_prefs no_backup code_cache app_webview; do
    mkdir -p "$D/$s" 2>/dev/null
done
mkdir -p /data/app-lib/$pkg 2>/dev/null

if [ -e "$D/lib" ] && [ ! -L "$D/lib" ]; then
    rm -rf "$D/lib" 2>/dev/null
fi
ln -sfn /data/app-lib/$pkg "$D/lib" 2>/dev/null

chown -R "$uid:$gid" "$D" /data/app-lib/$pkg 2>/dev/null
rc=$?
chmod 771 "$D" /data/app-lib/$pkg 2>/dev/null

mkdir -p /data/system/dropbox 2>/dev/null
chmod 777 /data/system/dropbox 2>/dev/null

echo "prepared $pkg uid=$uid gid=$gid chown_rc=$rc"
ls -ldn "$D" /data/app-lib/$pkg 2>&1
