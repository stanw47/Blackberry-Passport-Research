#!/bin/sh
# run_zygote.sh - run the A11 probe with the full Framework boot class path
# and call com.android.internal.os.ZygoteInit.main.
# Usage: ./run_zygote.sh [zygote]
cd /accounts/devuser/a11art || exit 1

export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/stubs:/accounts/devuser/a11art/libs:/accounts/devuser/a11art/androidlibs:/accounts/devuser/a11art/syslib:/accounts/devuser/a11art/servlibs
export ANDROID_ROOT=/accounts/devuser/a11art/root
export ANDROID_DATA=/accounts/devuser/a11art/root/data
export ANDROID_TZDATA_ROOT=/accounts/devuser/a11art/root/tzdata
export ANDROID_I18N_ROOT=/accounts/devuser/a11art/root/i18n
export ANDROID_ART_ROOT=/apex/com.android.art
export A11_APEX_ROOT=/accounts/devuser/a11art/apexroot
export SYSTEMSERVERCLASSPATH=/accounts/devuser/a11art/services.jar:/accounts/devuser/a11art/ethernet-service.jar:/accounts/devuser/a11art/perm/framework-permission.jar:/accounts/devuser/a11art/perm/service-permission.jar
export A11_BOOTCLASSPATH=/apex/com.android.art/javalib/core-oj.jar:/apex/com.android.art/javalib/core-libart.jar:/apex/com.android.art/javalib/core-icu4j.jar:/apex/com.android.art/javalib/okhttp.jar:/apex/com.android.art/javalib/bouncycastle.jar:/apex/com.android.art/javalib/apache-xml.jar:/accounts/devuser/a11art/conscrypt.jar:/accounts/devuser/a11art/framework.jar:/accounts/devuser/a11art/ext.jar:/accounts/devuser/a11art/telephony-common.jar:/accounts/devuser/a11art/ims-common.jar:/accounts/devuser/a11art/voip-common.jar:/accounts/devuser/a11art/android.hidl.base-V1.0-java.jar:/accounts/devuser/a11art/android.hidl.manager-V1.0-java.jar:/accounts/devuser/a11art/android.test.base.jar:/accounts/devuser/a11art/android.test.mock.jar:/accounts/devuser/a11art/android.test.runner.jar:/accounts/devuser/a11art/org.apache.http.legacy.jar:/accounts/devuser/a11art/framework-atb-backward-compatibility.jar:/accounts/devuser/a11art/framework-tethering.jar:/accounts/devuser/a11art/framework-wifi.jar:/accounts/devuser/a11art/framework-statsd.jar:/accounts/devuser/a11art/android.net.ipsec.ike.jar
[ -f /accounts/devuser/a11art/resttest.jar ] && A11_BOOTCLASSPATH="$A11_BOOTCLASSPATH:/accounts/devuser/a11art/resttest.jar"
[ -f /accounts/devuser/a11art/faketest.jar ] && A11_BOOTCLASSPATH="$A11_BOOTCLASSPATH:/accounts/devuser/a11art/faketest.jar"
export A11_BOOTCLASSPATH
export A11_IMAGE=/apex/com.android.art/javalib/boot.art
: "${A11_EXTRA:=-Xint;-Xmx32m;-Xss512k;-Xverify:none}"
export A11_EXTRA
# a11dispd owns the visible QNX window; the app child must not create a second
# (hidden) window that steals visibility or blocks on buffer starvation.
: "${A11_NO_LOCAL_SCREEN:=1}"
export A11_NO_LOCAL_SCREEN

ulimit -c 0
# DropBoxManagerService retries forever if this directory is absent, which
# floods the log and drives the system server into memory pressure.
mkdir -p "$ANDROID_DATA/system/dropbox" 2>/dev/null
chmod 777 "$ANDROID_DATA/system/dropbox" 2>/dev/null
exec ./a11artprobe "${1:-zygote}"
