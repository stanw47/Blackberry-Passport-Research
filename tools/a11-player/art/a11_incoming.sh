#!/bin/sh
# Drag/drop APK staging: anything placed in incoming/*.apk is copied into the
# A11 app staging tree, where the app-child PackageParser can load it.
cd /accounts/devuser/a11art || exit 1
mkdir -p incoming root/app
while true; do
    for f in incoming/*.apk; do
        [ -f "$f" ] || continue
        base=${f##*/}
        base=${base%.apk}
        safe=$(echo "$base" | sed 's/[^A-Za-z0-9._-]/_/g')
        mkdir -p "root/app/$safe"
        cp "$f" "root/app/$safe/$safe.apk"
        chmod 644 "root/app/$safe/$safe.apk"
        echo "$(date) staged $f -> root/app/$safe/$safe.apk" \
            >> a11_incoming.log
        mkdir -p incoming/done
        mv "$f" "incoming/done/$base.apk"
    done
    sleep 5
done
