#!/bin/sh
# Passport QNX-side boot service: the backend the Boot Chooser app will drive.
# Installed as /var/addons/passport/init/start.sh and run as root by AutoRoot's
# boot chain. It watches for a trigger file created by the app (or manually).
D=/accounts/1000/shared/misc
H=/accounts/devuser/haret
L=$D/passport_service.log

echo "service start $(date)" >> "$L"
chmod 666 "$L" 2>/dev/null

# Linux player: install generated launcher BARs on request and start the
# silent player when the Store or an app launcher asks for it.  The script is
# fed to sh via stdin because QNX pathtrust does not exec scripts from the
# shared area.
(
    S=$D/linux-player/linux-share
    cat "$S/launcherd.sh" | sh -s > /dev/shmem/launcherd.log 2>&1
) &

(
    while :; do
        if [ -f "$D/go_request" ]; then
            rm -f "$D/go_request"
            echo "go request $(date)" >> "$L"
            echo "msg::wakeupDevice" >> /pps/services/navigator/control 2>/dev/null
            /proc/boot/watchdog -d 4 >> "$L" 2>&1
            echo "watchdog_rc=$?" >> "$L"
            /base/bin/on -u 100:100 \
                -A io,allow,nonroot -A interrupt,allow,nonroot \
                -A mem_lock,allow,nonroot -A mem_phys,allow,nonroot \
                -e PYTHONHOME=/usr /base/usr/bin/python3.2 -u "$H/loader.py" \
                --code "$H/takeover.bin" --info "$H/takeover.json" \
                --zimage "$H/zImage" --initrd "$H/ramdisk.gz" \
                --dtb "$H/dtb-wolverine-v5-sd-boot-max1.dtb" \
                --no-test-picture --no-crumb --go --delay 0 >> "$L" 2>&1
            echo "loader_rc=$?" >> "$L"
        fi
        /bin/sleep 2
    done
) >> "$L" 2>&1 &
exit 0
