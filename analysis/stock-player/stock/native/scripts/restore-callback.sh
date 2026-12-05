#!/bin/sh
## Called by the OS when it finishes a restore to allow us to do any restore cleanup
## we might need to do.  We create a marker file for PackageManagerService to pick up
## on boot so it ensures the GIDs under /data/data are correct and for init to use
## to run the cleanup script.
## QNX-TODO: this script should go away completely once B&R has switched to creating
## the restore marker for us.
dataDir="/accounts/1000/appdata/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/"
restoreMarker="$dataDir/restore-complete"
touch $restoreMarker
chown android_system:android_system $restoreMarker
