#!/bin/sh
export PATH=/system/sbin:/system/bin:/system/xbin:$PATH
export LD_LIBRARY_PATH=/system/lib:$LD_LIBRARY_PATH
export ANDROID_ROOT=/system
export ANDROID_DATA=/data
export EXTERNAL_STORAGE=/sdcard
export ANDROID_PLAYER_HOME=/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
export BOOTCLASSPATH=/system/framework/core.jar:/system/framework/core-junit.jar:/system/framework/bouncycastle.jar:/system/framework/ext.jar:/system/framework/framework.jar:/system/framework/telephony-common.jar:/system/framework/voip-common.jar:/system/framework/mms-common.jar:/system/framework/android.policy.jar:/system/framework/services.jar:/system/framework/apache-xml.jar
# Run the arguments as the command
$*

