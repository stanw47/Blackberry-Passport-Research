/base/bin/on -u 100:100 -A io,allow,nonroot -A interrupt,allow,nonroot -A mem_lock,allow,nonroot -A mem_phys,allow,nonroot -e PYTHONHOME=/usr /base/usr/bin/python3.2 /accounts/devuser/haret/loader.py --code /accounts/devuser/haret/takeover.bin --info /accounts/devuser/haret/takeover.json --zimage /accounts/devuser/haret/zImage --initrd /accounts/devuser/haret/ramdisk.gz --dtb /accounts/devuser/haret/dtb-wolverine-v5-sd-boot.dtb --no-test-picture --no-crumb
echo ON_RC=$?
exit 0
