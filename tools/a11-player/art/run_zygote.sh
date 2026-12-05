#!/bin/sh
# run_zygote.sh - start the A11 runtime with the full framework boot class
# path.  A11_HOME is the read-only runtime tree; A11_RUN holds sockets and
# handoff files.  Defaults preserve the /accounts/devuser/a11art layout.
# Usage: ./run_zygote.sh [player|zygote|systemserver]
H="${A11_HOME:-/accounts/devuser/a11art}"
R="${A11_RUN:-$H/run}"
D="${ANDROID_DATA:-$H/a11data}"
mkdir -p "$R" "$D/system/dropbox" 2>/dev/null
chmod 777 "$R" "$D" "$D/system" "$D/system/dropbox" 2>/dev/null

export A11_HOME="$H"
export A11_RUN="$R"
export LD_LIBRARY_PATH="$H/shim:$H/stubs:$H/libs:$H/androidlibs:$H/syslib:$H/servlibs:$H/apexroot/com.android.art/lib:/proc/boot:/lib:/usr/lib:/lib/dll"
export ANDROID_ROOT="$H/root"
export ANDROID_DATA="$D"
export ANDROID_TZDATA_ROOT="$H/root/tzdata"
export ANDROID_I18N_ROOT="$H/root/i18n"
export ANDROID_ART_ROOT=/apex/com.android.art
export A11_APEX_ROOT="$H/apexroot"
export SYSTEMSERVERCLASSPATH="$H/services.jar:$H/ethernet-service.jar:$H/perm/framework-permission.jar:$H/perm/service-permission.jar"
export A11_BOOTCLASSPATH="/apex/com.android.art/javalib/core-oj.jar:/apex/com.android.art/javalib/core-libart.jar:/apex/com.android.art/javalib/core-icu4j.jar:/apex/com.android.art/javalib/okhttp.jar:/apex/com.android.art/javalib/bouncycastle.jar:/apex/com.android.art/javalib/apache-xml.jar:$H/conscrypt.jar:$H/framework.jar:$H/ext.jar:$H/telephony-common.jar:$H/ims-common.jar:$H/voip-common.jar:$H/android.hidl.base-V1.0-java.jar:$H/android.hidl.manager-V1.0-java.jar:$H/android.test.base.jar:$H/android.test.mock.jar:$H/android.test.runner.jar:$H/org.apache.http.legacy.jar:$H/framework-atb-backward-compatibility.jar:$H/framework-tethering.jar:$H/framework-wifi.jar:$H/framework-statsd.jar:$H/android.net.ipsec.ike.jar:$H/faketest.jar"
[ -f "$H/a11bridge.jar" ] && A11_BOOTCLASSPATH="$A11_BOOTCLASSPATH:$H/a11bridge.jar"
if [ "$1" = "systemserver" ]; then
    A11_BOOTCLASSPATH="$A11_BOOTCLASSPATH:$H/services.jar:$H/ethernet-service.jar:$H/perm/framework-permission.jar:$H/perm/service-permission.jar"
fi
export A11_BOOTCLASSPATH
export A11_IMAGE=/apex/com.android.art/javalib/boot.art
: "${A11_EXTRA:=-Xint;-Xmx32m;-Xss512k;-Xverify:none}"
export A11_EXTRA
: "${A11_NO_LOCAL_SCREEN:=1}"
export A11_NO_LOCAL_SCREEN

ulimit -c 0
exec "${A11_PROBE:-$H/a11artprobe}" "${1:-zygote}" "$H/libart.so"
