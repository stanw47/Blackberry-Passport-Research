#!/bin/sh
# a11_install.sh <pkg> <activity> [apk]
# Stage an unaltered APK for the single-process A11 app player.
# APK is normally uploaded to /accounts/devuser/a11art/incoming/<pkg>.apk.
set -e
cd /accounts/devuser/a11art || exit 1
pkg=$1
act=$2
src=${3:-incoming/$pkg.apk}
[ -n "$pkg" ] || { echo "usage: a11_install.sh <pkg> <activity> [apk]"; exit 2; }
[ -f "$src" ] || { echo "missing APK: $src"; exit 3; }

TMP=/accounts/devuser/a11art/tmp
APP_UID=${A11_APP_UID:-100111000}
APP_GID=${A11_APP_GID:-10011}
DATA=/data
mkdir -p "root/a11staged/$pkg" "$DATA/app-lib/$pkg" "$TMP"
mkdir -p "$DATA/data/$pkg/files" "$DATA/data/$pkg/cache" \
         "$DATA/data/$pkg/databases" "$DATA/data/$pkg/shared_prefs" \
         "$DATA/data/$pkg/no_backup" "$DATA/data/$pkg/code_cache" \
         "$DATA/data/$pkg/app_webview" "$DATA/data/$pkg/lib"
chown -R "$APP_UID:$APP_GID" "$DATA/data/$pkg" "$DATA/app-lib/$pkg" 2>/dev/null || true
chmod 771 "$DATA/data/$pkg" 2>/dev/null || true

cp "$src" "root/a11staged/$pkg/$pkg.apk"
chmod 644 "root/a11staged/$pkg/$pkg.apk"

rm -rf "$TMP/libs"
mkdir -p "$TMP/libs"
/usr/bin/unzip -o "root/a11staged/$pkg/$pkg.apk" \
    'lib/armeabi-v7a/*.so' -d "$TMP/libs" >/dev/null 2>&1 || true
if [ -d "$TMP/libs/lib/armeabi-v7a" ]; then
    cp "$TMP/libs/lib/armeabi-v7a/"*.so "$DATA/app-lib/$pkg/" 2>/dev/null || true
    chmod 755 "$DATA/app-lib/$pkg/"*.so 2>/dev/null || true
    chown "$APP_UID:$APP_GID" "$DATA/app-lib/$pkg/"*.so 2>/dev/null || true
fi

# Keep exactly one index entry for this package.
if [ -f root/app/index.txt ]; then
    /usr/bin/grep -v "^$pkg|" root/app/index.txt > root/app/index.txt.new 2>/dev/null || true
else
    : > root/app/index.txt.new
fi
echo "$pkg|$act|/accounts/devuser/a11art/root/a11staged/$pkg/$pkg.apk" >> root/app/index.txt.new
mv root/app/index.txt.new root/app/index.txt
chmod 644 root/app/index.txt

echo "installed $pkg"
echo "activity $act"
echo "apk /accounts/devuser/a11art/root/a11staged/$pkg/$pkg.apk"
ls -l "$DATA/app-lib/$pkg" 2>/dev/null || true
