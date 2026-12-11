#!/bin/sh
# Start the X server on the guest's simple framebuffer.
exec /usr/libexec/Xorg :0 \
    -config /etc/X11/xorg.conf \
    -sharevts -novtswitch -noreset \
    -logfile /tmp/xorg.log -verbose 3
