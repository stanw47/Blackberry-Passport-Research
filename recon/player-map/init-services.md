# init.cfg services + boot triggers

| line | service | binary | args |
|---|---|---|---|
| 555 | `console` | `sh` | `` |
| 566 | `adbd` | `adbd` | `` |
| 581 | `servicemanager` | `servicemanager` | `` |
| 619 | `zygote` | `app_process` | `-Xzygote /system/bin --zygote --start-system-server` |
| 627 | `drm` | `drmserver` | `` |
| 632 | `media` | `mediaserver` | `` |
| 640 | `bootanim` | `bootanimation` | `` |
| 647 | `installd` | `installd` | `` |
| 671 | `keystore` | `keystore` | `/data/misc/keystore` |
| 676 | `dumpstate` | `dumpstate` | `-s` |
| 694 | `flashlog` | `logcat` | `-f /data/log/flash.log -v time -r 256 -n 4` |
| 706 | `dumplog` | `logcat` | `-X -v brieftid` |

## Options

- `console`: class core; disabled; user shell; group log
- `adbd`: class core; socket adbd stream 660 system system; disabled
- `servicemanager`: class core; user system; group system; critical; onrestart restart zygote; onrestart restart media; onrestart restart drm
- `zygote`: class main; socket zygote stream 660 root system; onrestart restart media
- `drm`: class main; user drm; group drm system inet drmrpc
- `media`: class main; user media; group system audio camera inet net_bt net_bt_admin net_bw_acct drmrpc mediadrm sdcard_rw
- `bootanim`: class main; user graphics; group graphics; disabled; oneshot
- `installd`: class main; socket installd stream 660 root system
- `keystore`: class main; user keystore; group keystore drmrpc
- `dumpstate`: class main; socket dumpstate stream 660 shell log; disabled; oneshot
- `flashlog`: class main; user shell; group log; disabled
- `dumplog`: class main; user shell; group log

## Section triggers

- 20: `on init`
- 146: `on post-fs`
- 174: `on post-fs-data`
- 364: `on boot`
- 523: `on nonencrypted`
