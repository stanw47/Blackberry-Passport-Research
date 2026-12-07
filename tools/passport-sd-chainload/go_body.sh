D=/accounts/devuser/haret
LOG=$D/go.log
ARGS="--code $D/takeover.bin --info $D/takeover.json --zimage $D/zImage --initrd $D/ramdisk.gz --dtb $D/dtb-wolverine-v5-sd-boot.dtb --no-test-picture --no-crumb"
log() { echo "$*" >> $LOG; }
usb_configured() { /base/usr/bin/grep -q "usbd_state::DEVICE_STATE_CONFIGURED" /pps/services/usb/info.state 2>/dev/null; }
screen_on() {
    case "$(/base/bin/slog2info 2>/dev/null | /usr/bin/grep -E 'LCD is now (on|off)' | /usr/bin/tail -1)" in
    *"LCD is now on"*) return 0 ;;
    esac
    return 1
}
: > $LOG
log "go.sh started; waiting for USB unplug"
i=0
while usb_configured; do
    i=$((i + 1))
    if [ $i -ge 900 ]; then log "cable still in after 15 min: giving up"; exit 1; fi
    /base/usr/bin/sleep 1
done
log "USB unplugged"
/base/usr/bin/sleep 5
i=0
until screen_on; do
    i=$((i + 1))
    if [ $i -eq 1 ]; then log "waiting for screen on (tap the Passport)"; fi
    if [ $i -ge 300 ]; then log "screen off after 5 min: giving up"; exit 1; fi
    /base/usr/bin/sleep 1
done
log "screen on; starting loader"
/bin/sync
/base/bin/on -u 100:100 -A io,allow,nonroot -A interrupt,allow,nonroot -A mem_lock,allow,nonroot -A mem_phys,allow,nonroot -e PYTHONHOME=/usr /base/usr/bin/python3.2 -u $D/loader.py $ARGS --go --delay 0 >> $LOG 2>&1
log "loader.py returned $?: QNX not stopped"
