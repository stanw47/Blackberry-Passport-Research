#!/bin/sh
# start_probe_root.sh - launched through /base/bin/__root.
# Bench copy for /accounts/devuser/a11art (the BAR payload will use /apps/a11payload).
export A11BIN=/accounts/devuser/a11art
export A11_PROBE=/accounts/devuser/a11art/a11artprobe
export A11_EXTRA='-Xint;-Xmx64m;-Xss512k;-Xverify:none'
export A11_NO_LOCAL_SCREEN=1
export A11_LAUNCH_DELAY=0
export A11_REG_ASSETS=1
# Required: installs the generic-JNI trampoline hook that suppresses the
# mismatched VirtualRefBasePtr.nDecStrong release (otherwise ART jumps to 0).
export A11_JNIPROBE=1
exec /accounts/devuser/a11art/a11run 0 0 /bin/sh /accounts/devuser/a11art/run_zygote.sh player
