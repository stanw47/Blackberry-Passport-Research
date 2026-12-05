#!/bin/sh
# A11 replacement for the 4.3 core-start script.
# The 4.3 services (lowmemorykiller/android_resmgr/epolld/logd/binder/shrimp)
# are intentionally not started.  The stock player app's /system/bin/init is
# replaced by a11core, which starts the A11 player-boundary relay instead.
# Original: /var/rootdata/a11_backup/start-android-core.sh
exit 0
