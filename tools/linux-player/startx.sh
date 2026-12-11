#!/bin/sh
# Start the X server on the guest's simple framebuffer.
rm -f /tmp/.X0-lock /tmp/.X11-unix/X0
exec /usr/libexec/Xorg :0 \
    -config /etc/X11/xorg.conf \
    -sharevts -novtswitch -noreset -nolock \
    -logfile /tmp/xorg.log -verbose 3
