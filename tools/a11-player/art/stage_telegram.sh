#!/bin/sh
# Stage the original Telegram APK into the A11 app player tree.
set -e
cd /accounts/devuser/a11art || exit 1
pkg=org.telegram.messenger.web
TMP=/accounts/devuser/a11art/tmp
APP_UID=${A11_APP_UID:-100111000}
APP_GID=${A11_APP_GID:-10011}
DATA=/data
mkdir -p root/a11staged/$pkg "$DATA/app-lib/$pkg" "$TMP"
mkdir -p "$DATA/data/$pkg/files" "$DATA/data/$pkg/cache" \
         "$DATA/data/$pkg/databases" "$DATA/data/$pkg/shared_prefs" \
         "$DATA/data/$pkg/no_backup" "$DATA/data/$pkg/code_cache" \
         "$DATA/data/$pkg/app_webview" "$DATA/data/$pkg/lib"
chown -R "$APP_UID:$APP_GID" "$DATA/data/$pkg" "$DATA/app-lib/$pkg" 2>/dev/null || true
chmod 771 "$DATA/data/$pkg" 2>/dev/null || true
cp telegram.apk root/a11staged/$pkg/$pkg.apk
chmod 644 root/a11staged/$pkg/$pkg.apk
rm -rf "$TMP/tglibs"
mkdir -p "$TMP/tglibs"
/usr/bin/unzip -o root/a11staged/$pkg/$pkg.apk 'lib/armeabi-v7a/*.so' -d "$TMP/tglibs" >/dev/null
cp "$TMP/tglibs/lib/armeabi-v7a/"*.so "$DATA/app-lib/$pkg/" 2>/dev/null || true
chmod 755 "$DATA/app-lib/$pkg/"*.so 2>/dev/null || true
chown "$APP_UID:$APP_GID" "$DATA/app-lib/$pkg/"*.so 2>/dev/null || true
echo STAGED
ls -l root/a11staged/$pkg/$pkg.apk
ls -l "$DATA/app-lib/$pkg"
