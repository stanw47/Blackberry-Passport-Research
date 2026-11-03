#!/bin/sh
# Installed as /var/addons/a11runtime/init/start.sh.  The AutoRoot v4 btool
# boot hook runs this as root in the background.
LOG=/var/rootdata/a11boot.log
echo "=== $(date) a11 addon start ===" >> "$LOG"
if [ ! -f /var/rootdata/a11_autostart ]; then
    echo "a11 autostart disabled" >> "$LOG"
    exit 0
fi
S=/apps/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8/native
if [ -f /accounts/devuser/a11art/a11shell ]; then
    cp /accounts/devuser/a11art/a11shell "$S/navigatorshell.new"
    chown apps:10012 "$S/navigatorshell.new"
    chmod 755 "$S/navigatorshell.new"
    mv "$S/navigatorshell.new" "$S/navigatorshell"
    echo "a11 shell installed" >> "$LOG"
fi
on -d -u devuser /bin/sh /accounts/devuser/a11art/a11_boot.sh >> "$LOG" 2>&1
if [ -f /var/rootdata/a11_stop43 ] && \
   [ ! -f /var/rootdata/a11_stop43_off ]; then
    echo "starting 4.3 stop loop" >> "$LOG"
    (
        while [ ! -f /var/rootdata/a11_stop43_off ]; do
            slay -f -s 9 zygote 2>/dev/null
            slay -f -s 9 system_server 2>/dev/null
            slay -f -s 9 com.android.systemapps 2>/dev/null
            slay -f -s 9 android_resmgr 2>/dev/null
            sleep 2
        done
        echo "4.3 stop loop ended" >> "$LOG"
    ) &
fi
exit 0
