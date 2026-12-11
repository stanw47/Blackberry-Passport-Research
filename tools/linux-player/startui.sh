#!/bin/sh
# Start the Passport Linux Store on display :0.
# No window manager: TWM grabs the X server while managing the first app
# window after the Store withdraws, which freezes every X client.  The Store
# and app windows map/withdraw themselves; the player owns the card focus.
: > /etc/apk/repositories
export DISPLAY=:0
export PATH=/mnt:$PATH

# Keep the VM screen awake; the framebuffer is a static picture between app
# events and X DPMS would otherwise blank it.
if ! command -v xset >/dev/null 2>&1; then
    tar -xzf /mnt/apk/xset-1.2.5-r1.apk -C / 2>/dev/null
fi
xset s off -dpms 2>/dev/null

if command -v xsetroot >/dev/null 2>&1; then
    xsetroot -solid "#20242c" 2>/dev/null
fi
exec wish /mnt/installer.tk
