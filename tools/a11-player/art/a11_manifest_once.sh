#!/bin/sh
# a11_manifest_once.sh <id> <dir>
# One-shot stock-installer manifest/icon generator: run the player JVM with
# A11_MANIFEST_ONLY and exit after writing /dev/shmem/a11_manifest_response.
cd /accounts/devuser/a11art || exit 1
id=$1
dir=$2
[ -n "$id" ] && [ -n "$dir" ] || { echo "usage: a11_manifest_once.sh <id> <dir>"; exit 2; }
export A11_MANIFEST_ONLY=1
export A11_MANIFEST_ID="$id"
export A11_MANIFEST_DIR="$dir"
export A11_PLAYER=1
export A11_HEADLESS=1
export A11_EXTRA="-Xint;-Xmx64m;-Xss512k;-Xverify:none"
export ANDROID_DATA=/data
if [ -x ./a11run ]; then
    ./a11run 100111000 10011 /bin/sh run_zygote.sh player
else
    sh run_zygote.sh player
fi
