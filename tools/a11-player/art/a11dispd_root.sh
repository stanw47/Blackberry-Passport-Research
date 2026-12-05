#!/bin/sh
# Run a11dispd with a screen WM context (requires root).  The trap keeps the
# daemon alive after the root SSH channel closes; exec preserves the ignored
# SIGHUP disposition in a11dispd.
trap '' HUP
cd /accounts/devuser/a11art || exit 1
exec ./a11dispd >> a11dispd.log 2>&1
