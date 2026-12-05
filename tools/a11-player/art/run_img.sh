#!/bin/sh
# run_img.sh - run the A11 ART probe against the real A11 boot image.
# Usage: ./run_img.sh [creates|create]
cd /accounts/devuser/a11art || exit 1

export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/stubs:/accounts/devuser/a11art/libs:/accounts/devuser/a11art/androidlibs:/accounts/devuser/a11art/syslib
export ANDROID_ROOT=/accounts/devuser/a11art/root
export ANDROID_DATA=/accounts/devuser/a11art/root/data
export ANDROID_TZDATA_ROOT=/accounts/devuser/a11art/root/tzdata
export ANDROID_I18N_ROOT=/accounts/devuser/a11art/root/i18n
export ANDROID_ART_ROOT=/apex/com.android.art
export A11_BOOTCLASSPATH=/apex/com.android.art/javalib/core-oj.jar:/apex/com.android.art/javalib/core-libart.jar:/apex/com.android.art/javalib/core-icu4j.jar:/apex/com.android.art/javalib/okhttp.jar:/apex/com.android.art/javalib/bouncycastle.jar:/apex/com.android.art/javalib/apache-xml.jar
export A11_IMAGE=/apex/com.android.art/javalib/boot.art
export A11_EXTRA='-Xint;-Xmx64m'

ulimit -c 0
exec ./a11artprobe "${1:-creates}"
