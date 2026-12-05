#!/bin/sh
# start_probe_root.sh - launched through /base/bin/__root.
# BB10/QNX denies /data traversal to non-root uids on this device, so the
# in-process A11 runtime runs as root; the screen window owner (a11dispd)
# stays in the android_root player domain.
export A11BIN=/apps/a11payload
export A11_PROBE=/apps/a11payload/a11artprobe
export A11_EXTRA='-Xint;-Xmx64m;-Xss512k;-Xverify:none'
export A11_NO_LOCAL_SCREEN=1
export A11_LAUNCH_DELAY=0
export A11_REG_ASSETS=1
# Required: installs the generic-JNI trampoline hook that suppresses the
# mismatched VirtualRefBasePtr.nDecStrong release (otherwise ART jumps to 0).
export A11_JNIPROBE=1
exec /apps/a11payload/a11run 0 0 /bin/sh /apps/a11payload/run_zygote.sh player
