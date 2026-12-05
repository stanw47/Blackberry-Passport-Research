#!/bin/sh
dataDir="/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata"
rm -rf "$dataDir/dalvik-cache"
# remove media databases, they will be recreated
rm -f "$dataDir/data/com.qnx.providers.media/databases/external.db" \
  "$dataDir/data/com.qnx.providers.media/databases/external.db-shm" \
  "$dataDir/data/com.qnx.providers.media/databases/external.db-wal"
rm -f "$dataDir/data/com.qnx.providers.media/databases/internal.db" \
  "$dataDir/data/com.qnx.providers.media/databases/internal.db-shm" \
  "$dataDir/data/com.qnx.providers.media/databases/internal.db-wal"
