echo USB_PPS
ls -l /pps/services/usb/info.state 2>&1
cat /pps/services/usb/info.state 2>&1 | sed -n '1,40p'
echo TOOLS
ls -l /base/bin/slog2info /base/bin/date /base/bin/sleep 2>&1
echo LCD
/base/bin/slog2info 2>/dev/null | grep -E 'LCD is now (on|off)' | tail -3 2>&1
echo DONE
exit 0
