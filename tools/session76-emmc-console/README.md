# emmc-console — ESP32-S3 in-circuit eMMC console (SPI mode)

Read / write / erase an eMMC **over SPI** (chip stays on the board), read + change
EXT_CSD (incl. write-protect registers), switch to boot partitions, and send raw /
vendor (CMD56) commands for the Toshiba / SK Hynix WP research.

## Wiring (eMMC in SPI mode)
| eMMC pin | signal | ESP32-S3 GPIO (defaults, change in emmc.h) |
|---|---|---|
| CLK      | SCK    | GPIO12 |
| CMD      | MOSI   | GPIO11 |
| DAT0     | MISO   | GPIO13 |
| DAT3     | CS     | GPIO10 |
| VCC      | 3.3 V  | (see notes) |
| VCCQ     | 1.8/3.3| use level shifter if the board rail is 1.8 V |
| VSS      | GND    | common GND with ESP32 |

Notes
- The eMMC enters SPI mode when **CS(DAT3)** is asserted during CMD0 (CRC 0x95).
- On the Passport/Priv the phone rail is **1.8 V VCCQ** (HS400) → use the level
  converter on CLK/CMD/DAT0/DAT3. If you power the chip independently at 3.3 V
  (isolated), you can wire direct.
- **Never** back-feed the phone's 1.8 V rail with 3.3 V.
- The SoC must not be driving the bus (powered off / held in reset).

## Build & flash
ESP-IDF v6.1 lives at `C:\esp\v6.1\esp-idf`; activate with the EIM profile
(the repo `export.ps1` fails on this box because the venv path differs):

```
powershell -NoProfile -ExecutionPolicy Bypass -Command ". 'C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1'; idf.py build"
```

Flashing needs manual download mode on this board (auto-reset does not work):
hold **BOOT**, tap **RST**, release **BOOT**, then

```
idf.py -p COMx flash
```

After flashing the chip stays in download mode — tap **RST** once to boot the app.

## CLI (USB serial + Wi-Fi)
USB serial: the CDC port (VID 303A) at 115200, line-based.
Wi-Fi: **STA** joins the credentials in `main/wifi_creds.h` (git-ignored,
copy from `wifi_creds.example.h`); on failure it falls back to AP
`EMMC-CONSOLE` / `emmc1234`. TCP console on port **8080**, and mDNS
`emmc-console.local`.

Change credentials at runtime (stored in NVS, survives re-flash):
`wifi <ssid> <pass>` (reboots) or `wifi` to show the IP.

Host helper (scripted dumps/writes over serial or TCP):
```
python host/emmc_cli.py -t 192.168.100.128 info
python host/emmc_cli.py -t 192.168.100.128 part 1
python host/emmc_cli.py -t 192.168.100.128 dump 0 8192 boot0.bin
python host/emmc_cli.py -t 192.168.100.128 writefile 0 boot0_new.bin
```

Commands:
```
info                 card info (CID/CSD, ext_csd rev, capacity, vendor guess)
extcsd               hex dump of the 512-byte EXT_CSD
wp                   decode BOOT_WP(173) / USER_WP(171) / BOOT_WP_STATUS(174)
wpclear              try to clear BOOT_WP + USER_WP (reports result)
part <0|1|2>         set PARTITION_ACCESS (0 user, 1 boot0, 2 boot1)
read <lba> <n>       read n blocks -> hex
write <lba> <hex>    write one block from hex string
erase <lba> <n>      erase range (CMD35/36 + CMD38)
wipe                 erase the whole user area
bootread <lba> <n>   read n blocks from the current boot partition
bootwrite <lba> <hex> write one block to the current boot partition
cmd56 <arg> [hex]    vendor command (Toshiba/Hynix WP research)
raw <cmd> <arg> [hex] raw eMMC command (24-bit arg)
```

## WP reality check
- **BOOT_WP / USER_WP** can be cleared by writing EXT_CSD bytes 173 / 171 **only if
  they are not permanently set** (B_PERM_WP_EN / permanent USER_WP).
- `wp` decodes the current state; `wpclear` attempts the standard clear and reports.
- Vendor-specific unprotect (Toshiba `CMD56` / Hynix) is research: use `cmd56`/`raw`
  to probe. Some chips are one-time-locked at the factory and cannot be cleared in
  software.
