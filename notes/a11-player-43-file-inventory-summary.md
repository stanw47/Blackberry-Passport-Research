# 4.3 player file inventory summary

Generated from recon/player-map/inventory.tsv (1087 files under the player app).

## By group

| group | files |
|---|---:|
| META-INF | 5 |
| images | 55 |
| native/other | 8 |
| other | 3 |
| sbin | 2 |
| scripts | 19 |
| system/bin | 68 |
| system/etc | 236 |
| system/fonts | 54 |
| system/lib | 181 |
| system/other | 414 |
| system/usr | 40 |
| system/xbin | 2 |

## By A11 disposition

| disposition | files |
|---|---:|
| keep-daemon | 5 |
| keep-descriptor | 1 |
| keep-integrity | 5 |
| keep-root | 1 |
| keep-stock | 1010 |
| not-used | 64 |
| replace-a11core | 1 |

## Executables and scripts

| path | size | disposition | note |
|---|---:|---|---|
| native/sbin/adbd | 78796 | keep-stock | android_launcher/adbd; launcher is the exec seam |
| native/sbin/android_launcher | 18056 | keep-stock | android_launcher/adbd; launcher is the exec seam |
| native/scripts/android-player-cmd.sh | 704 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/ap-startup-peak-mem-usage.sh | 1795 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/capture-logs.py | 71103 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/clean-android-core.sh | 620 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/kill-android-apps.sh | 176 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/kill-android-core.sh | 313 | keep-stock | stock core kill helper |
| native/scripts/launch-android.sh | 149 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/launch-app.sh | 251 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/logs_minimal.txt | 231 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/ls-oom-adj.sh | 534 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/ps-android-apps.sh | 158 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/ps-android-core.sh | 305 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/reboot-android.sh | 293 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/restart-android-core-wrapper.sh | 360 | keep-stock | supervisor liveness check (binder+init+lowmemorykiller) |
| native/scripts/restart-android-core.sh | 2404 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/restore-callback.sh | 609 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/restore-cleanup.sh | 591 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/scripts/start-android-core.sh | 1198 | keep-stock | starts QNX bridge daemons; required for supervisor/AutoRoot |
| native/scripts/stop-android.sh | 171 | keep-stock | stock player scripts; A11 uses payload scripts |
| native/system/bin/abcc | 9656 | not-used | 4.3 player runtime binary |
| native/system/bin/am | 191 | not-used | 4.3 player runtime binary |
| native/system/bin/android_resmgr | 39408 | not-used | 4.3 player runtime binary |
| native/system/bin/app_process | 13908 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/binder | 30440 | keep-daemon | started by stock start-android-core.sh |
| native/system/bin/bmgr | 199 | not-used | 4.3 player runtime binary |
| native/system/bin/bootanimation | 22388 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/bu | 156 | not-used | 4.3 player runtime binary |
| native/system/bin/bugreport | 5504 | not-used | 4.3 player runtime binary |
| native/system/bin/cat | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/chmod | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/chown | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/cmp | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/content | 207 | not-used | 4.3 player runtime binary |
| native/system/bin/dalvikvm | 9624 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/dexopt | 9684 | not-used | 4.3 player runtime binary |
| native/system/bin/drmserver | 79952 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/dumpstate | 38668 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/dumpsys | 9716 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/epolld | 13808 | keep-daemon | started by stock start-android-core.sh |
| native/system/bin/exe_shim | 43124 | not-used | 4.3 player runtime binary |
| native/system/bin/getprop | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/gzip | 9660 | not-used | 4.3 player runtime binary |
| native/system/bin/ime | 194 | not-used | 4.3 player runtime binary |
| native/system/bin/init | 59204 | replace-a11core | player core seam; android_launcher execs it |
| native/system/bin/input | 201 | not-used | 4.3 player runtime binary |
| native/system/bin/installd | 30688 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/keystore | 38736 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/linker | 320088 | not-used | 4.3 player runtime binary |
| native/system/bin/linker_helper | 39020 | not-used | 4.3 player runtime binary |
| native/system/bin/ln | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/log | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/logcat | 13888 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/logd | 14456 | keep-daemon | started by stock start-android-core.sh |
| native/system/bin/logwrapper | 16400 | not-used | 4.3 player runtime binary |
| native/system/bin/lowmemorykiller | 14128 | keep-daemon | started by stock start-android-core.sh |
| native/system/bin/ls | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/media | 210 | not-used | 4.3 player runtime binary |
| native/system/bin/mediaserver | 13888 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/mkdir | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/mksh | 158188 | not-used | 4.3 player runtime binary |
| native/system/bin/monkey | 217 | not-used | 4.3 player runtime binary |
| native/system/bin/mv | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/pm | 191 | not-used | 4.3 player runtime binary |
| native/system/bin/printenv | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/ps | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/r | 6004 | not-used | 4.3 player runtime binary |
| native/system/bin/requestsync | 188 | not-used | 4.3 player runtime binary |
| native/system/bin/rild | 5536 | not-used | 4.3 player runtime binary |
| native/system/bin/rm | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/rmdir | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/screencap | 9712 | not-used | 4.3 player runtime binary |
| native/system/bin/sensorservice | 5516 | not-used | 4.3 player runtime binary |
| native/system/bin/service | 13852 | not-used | 4.3 player runtime binary |
| native/system/bin/servicemanager | 9780 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/setprop | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/settings | 178 | not-used | 4.3 player runtime binary |
| native/system/bin/sh | 158188 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/shrimp | 71808 | keep-daemon | started by stock start-android-core.sh |
| native/system/bin/sleep | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/start | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/stop | 22232 | not-used | 4.3 player runtime binary |
| native/system/bin/surfaceflinger | 9644 | not-used | 4.3 player runtime binary |
| native/system/bin/svc | 192 | not-used | 4.3 player runtime binary |
| native/system/bin/system_server | 5500 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/toolbox | 22232 | not-used | 4.3 Android runtime/service; A11 is single-process |
| native/system/bin/uiautomator | 3748 | not-used | 4.3 player runtime binary |
| native/system/bin/wm | 190 | not-used | 4.3 player runtime binary |
| native/system/xbin/btool | 1932 | keep-root | AutoRoot v4 btool/pathtrust boot chain |
| native/system/xbin/dexdump | 60036 | not-used | 4.3 helper |

## Top-level native files

| path | size | disposition |
|---|---:|---|
| META-INF/AUTHOR.EC | 675 | keep-integrity |
| META-INF/AUTHOR.SF | 176440 | keep-integrity |
| META-INF/MANIFEST.MF | 212550 | keep-integrity |
| META-INF/RDK.EC | 675 | keep-integrity |
| META-INF/RDK.SF | 176440 | keep-integrity |
| native/autolaunch.cfg | 0 | keep-stock |
| native/blackberry-tablet.xml | 18663 | keep-descriptor |
| native/default.cfg | 117 | keep-stock |
| native/icon.png | 2873 | keep-stock |
| native/images/bucket_10/core_textselection_enabled.png | 1622 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_base.png | 16792 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_drag_handle.png | 859 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_drag_handle_pressed.png | 859 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_pressed.png | 19391 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_tap_down.png | 923 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_tap_left.png | 2352 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_tap_right.png | 2271 | keep-stock |
| native/images/bucket_10/core_textselection_fcc_tap_up.png | 934 | keep-stock |
| native/images/bucket_10/ic_drag.png | 109 | keep-stock |
| native/images/bucket_10/ic_left.png | 2164 | keep-stock |
| native/images/bucket_10/ic_right.png | 2128 | keep-stock |
| native/images/bucket_12/core_textselection_enabled.png | 1720 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_base.png | 20288 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_drag_handle.png | 991 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_drag_handle_pressed.png | 991 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_pressed.png | 23353 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_tap_down.png | 928 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_tap_left.png | 2668 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_tap_right.png | 2641 | keep-stock |
| native/images/bucket_12/core_textselection_fcc_tap_up.png | 970 | keep-stock |
| native/images/bucket_12/ic_drag.png | 110 | keep-stock |
| native/images/bucket_12/ic_left.png | 2511 | keep-stock |
| native/images/bucket_12/ic_right.png | 2464 | keep-stock |
| native/images/bucket_8/core_textselection_enabled.png | 1543 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_base.png | 12532 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_drag_handle.png | 706 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_drag_handle_pressed.png | 706 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_pressed.png | 14445 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_tap_down.png | 738 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_tap_left.png | 2018 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_tap_right.png | 1988 | keep-stock |
| native/images/bucket_8/core_textselection_fcc_tap_up.png | 762 | keep-stock |
| native/images/bucket_8/ic_drag.png | 109 | keep-stock |
| native/images/bucket_8/ic_left.png | 1907 | keep-stock |
| native/images/bucket_8/ic_right.png | 1883 | keep-stock |
| native/images/bucket_9/core_textselection_enabled.png | 1491 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_base.png | 14731 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_drag_handle.png | 829 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_drag_handle_pressed.png | 852 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_pressed.png | 20224 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_tap_down.png | 829 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_tap_left.png | 2179 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_tap_right.png | 2145 | keep-stock |
| native/images/bucket_9/core_textselection_fcc_tap_up.png | 824 | keep-stock |
| native/images/bucket_9/ic_drag.png | 109 | keep-stock |
| native/images/bucket_9/ic_left.png | 2030 | keep-stock |
| native/images/bucket_9/ic_right.png | 1989 | keep-stock |
| native/images/default_audio_track.png | 466624 | keep-stock |
| native/images/splash-landscape.jpg | 153343 | keep-stock |
| native/images/splash-portrait.jpg | 146910 | keep-stock |
| native/images/virtualkeys-landscape.png | 2414 | keep-stock |
| native/images/virtualkeys-portrait.png | 1015 | keep-stock |
| native/images/virtualkeys.320x80.png | 1015 | keep-stock |
| native/images/virtualkeys.80x320.png | 2414 | keep-stock |
| native/init.cfg | 27835 | not-used |
| native/splash-landscape.png | 151167 | keep-stock |
| native/splash-portrait.png | 145770 | keep-stock |
| native/version.txt | 31 | keep-stock |
