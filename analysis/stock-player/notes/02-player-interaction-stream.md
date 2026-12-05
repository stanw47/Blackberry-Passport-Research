# Player interaction stream (what the stock player touches)

## 1. Boot/launch stream

```
navigator/shell (card)
  -> /pps/services/launcher/control  msg::start / dat::sys.android... / id::
  -> /base/sbin/launcher + /base/usr/sbin/bslauncher
     -> package verify/authman/capabilities/launch delegate
  -> /apps/sys.android.../native/sbin/android_launcher
     -> setgroups/setregid/setreuid(800)
     -> fork scripts/restart-android-core-wrapper.sh
     -> exec /system/bin/init android_core
  -> stock start-android-core.sh: lowmemorykiller, android_resmgr, epolld,
     logd, binder, shrimp
  -> init reads native/init.cfg: servicemanager, zygote/app_process,
     system_server, drmserver, mediaserver, installd, keystore, bootanimation
  -> shell opens /pps/services/android/status?wait,delta
  -> shell writes launch message to /pps/services/android/control:
     msg=launch, android_uri, pid, angle, group_name
  -> player joins android.framebuffer to <shellpid><dname>
```

## 2. QNX objects/devices

PPS:
- `/pps/services/launcher/control` (launcher start/invoke)
- `/pps/services/android/control` (shell -> player launch/group/close)
- `/pps/services/android/status` (player -> shell state/window)
- `/pps/services/navigator/control` (navigator events)
- `/pps/system/installer/upd/current` (installer jobs)
- `/pps/system/installer/registeredapps`, `appdetails`, navigator applications
- `/pps/system/development/control` (debug-token/author check)
- `/pps/system/launcher_priority`, `/pps/system/bslauncher`
- `/pps/services/power`, `/pps/services/backlight`, `/pps/services/audio`, ...

Devices:
- `/dev/android/lowmemorykiller`, `/dev/android/epoll`, `/dev/android/eventfd`
- `/dev/android/acquire_partial_wake_lock` / `release_partial_wake_lock`
- `/dev/binder`, `/dev/log/main`, `/dev/log/system`
- `/dev/screen`, `/dev/authman`, `/dev/bslauncher`
- `/dev/shmem/*` (logs, launch URI, group name)

Display/input:
- QNX Screen: `pb-android-player-application-window`, ID string
  `android.framebuffer`, shell group `<shell-pid><dname>`
- player input server 127.0.0.1:4462; MTOUCH_TOUCH=100, MOVE=101, RELEASE=102

Data:
- real `/data`: `/data/data/<pkg>`, `/data/app-lib/<pkg>`,
  `/data/system/dropbox`, `/data/dalvik-cache`, `/data/misc/keystore`
- app tree `/apps/sys.android.../native`; app data
  `/accounts/1000/appdata/sys.android...`
- `/accounts/devuser/a11art` payload (pathtrust-marked A11 runtime)

Lesson/trust:
- `/proc/boot/pathtrust` per boot/per inode/filesystem; `!file` marks one file;
  directories do not recurse; mark after final write; app tree/launcher domain
  vs /accounts mount view differ.
- AutoRoot/btool root chain depends on the stock player start path; breaking
  the player breaks root (session76 incident).

## 3. Files and roles

See `notes/a11-player-43-file-inventory.csv` and the summary for all 1,087
files. Key groups:
- `sbin/android_launcher`: sets uid/gid 800, forks supervisor, execs init.
- `scripts/start-android-core.sh`: starts the five QNX bridge daemons.
- `scripts/restart-android-core-wrapper.sh`/`restart-android-core.sh`:
  supervisor/liveness.
- `system/bin/init`: 4.3 init, reads init.cfg.
- `system/bin/app_process`, `system_server`, `servicemanager`: 4.3 runtime.
- `system/bin/binder`, `lowmemorykiller`, `android_resmgr`, `epolld`, `logd`,
  `shrimp`: QNX bridge daemons kept by A11.
- `system/bin/installd`, `keystore`: data/keystore.
- `system/lib/libbionic.so`, `libbinder.so`, `libhwcwindow.so`,
  `libframebuffer_screen.so`, `libandroidloader.so`: native bridge.
- `init.cfg`: 4.3 service definitions (not read by A11).
- `blackberry-tablet.xml`: app permissions/actions/assets.
- `META-INF/MANIFEST.MF`, `RDK.SF/EC`, `AUTHOR.SF/EC`: package identity,
  asset list, signature/cert chain.

## 4. Dynamic probes after root restore

- `slog2info -b launcher`, `-b bslauncher`, `-b authman`, `-b installer`,
  `-b player` (root or nto group).
- Snapshot PPS objects before/after a card tap; especially launcher control,
  android control/status, registeredapps, development control.
- `/proc/<pid>/mappings`, `/proc/<pid>/fd`, `/proc/<pid>/as` owner/gid.
- `pathtrust -t` for every app binary/lib; exec/dlopen tests per file.
- Screen window/group properties; input server 4462; TOUCHIN.
- Installer result/progress and launcher verify cache invalidation
  (`manifest_timestamp`, `manifest gid`).
