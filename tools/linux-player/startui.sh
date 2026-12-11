#!/bin/sh
# Start the Passport Linux app-store UI on display :0.
: > /etc/apk/repositories
export DISPLAY=:0
exec wish /mnt/installer.tk
