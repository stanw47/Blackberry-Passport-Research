#!/bin/sh
# Restore the stock 4.3 navigator shell and disable A11 autostart / stop loop.
touch /var/rootdata/a11_stop43_off
rm -f /var/rootdata/a11_autostart /var/rootdata/a11_stop43
S=/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native
if [ -f "$S/navigatorshell.real" ]; then
    cp "$S/navigatorshell.real" "$S/navigatorshell.new"
    chown apps:10012 "$S/navigatorshell.new"
    chmod 555 "$S/navigatorshell.new"
    mv "$S/navigatorshell.new" "$S/navigatorshell"
    echo "stock navigatorshell restored"
else
    echo "backup missing: $S/navigatorshell.real" >&2
fi
slay -f -s 9 a11artprobe 2>/dev/null
slay -f -s 9 a11dispd 2>/dev/null
slay -f -s 9 sys.android.shell 2>/dev/null
echo "A11 stopped. Reboot to restart the 4.3 runtime if it was stopped."
