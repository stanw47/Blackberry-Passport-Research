# Replacement contract — what a new player must supply

Derived from the stock container (`recon/passport-runtime-4.3/`) and
`recon/player-map/`. Goal: define the minimum a **second, parallel player**
needs so BBB10 will launch it, without touching the stock player.

---

## 1. Package layer (BB10 side)

| requirement | evidence |
|---|---|
| `.bar` with `META-INF/MANIFEST.MF` as the authoritative manifest | session54-wip (installer source) |
| every non-exempt asset listed with a digest | `AbstractBar.verify()` asset-list check |
| `Package-Name` + 27/28-char `Package-Id` → dname `<name>.<id2pps(id)>` | `id2pps()` |
| `Entry-Point` + `Entry-Point-Type: Qnx/Elf` | stock descriptor |
| `Entry-Point-User-Actions: access_shared,android_player` | `native/blackberry-tablet.xml` |
| `Entry-Point-System-Actions: run_native` | same |
| installer cron: PPS job `/pps/system/installer/upd/current/job.<x>` | `sud_install_package` |
| catalogs populated: Navcat / Detailcat / Registercat | `Application._register` |
| signed? **no** — device runs `[installer] module=unsigned` | `/etc/system/config/sud.cfg` |

Capability gate: `/etc/authman/sys.res` `android_player` block is a plaintext
`deny *` / `allow <dname>` list — root-writable, one line to add.

## 2. Runtime core (must exist per player)

Started by the container's own scripts, in this order, **before** Android init:

| process | provides | note |
|---|---|---|
| `lowmemorykiller` | `/dev/android/lowmemorykiller` | fork/kill policy |
| `android_resmgr` | `/data` (and other Android paths) | QNX resmgr |
| `epolld` | `/dev/android/epoll` | epoll emulation |
| `logd` | `/dev/log/main`, `/dev/log/system` | Android logging |
| `binder` | `/dev/binder` | **userspace resmgr**, protocol 7 |
| `shrimp` | debug/console | optional |

Then `init android_core` starts (from `native/init.cfg`): `servicemanager`,
`zygote` (`app_process -Xzygote … --start-system-server`), `drm`, `media`,
`bootanim`, `installd`, `keystore`, `dumpstate`, `flashlog`, `dumplog`.

**SurfaceFlinger is *not* an init service here** — `system_init.startsurfaceflinger 1`
and the service block is commented out, i.e. **system_server starts it**.

## 3. QNX-side libraries the package must find (not shipped in the dump)

`libc.so.3`, `libm.so.2`, `libcpp-ne.so.4`, `libslog2.so.1`, `libsocket.so.3`,
`libpps.so.1`, `libscreen.so.1`, `libnbutil.so.1`, `libimg.so.1`,
`libaudio_manager.so.1`, `libasound.so.2`, `libcamapi.so.1`, `libcsm.so.1`,
`liblocation_manager.so.1`, `libmmrndclient.so.1`, `libbtapi.so.1`,
`libforensics.so.1`, `libinput_client.so.1`, `libinput_utilities.so.1`,
`libclipboard.so.1`, `libtrackpad_converter.so.1`, `libbb_a11y_*.so.1`,
`libresarb.so.1`, `libsensor.so.1`, `libPushService.so.1`, `libstrm.so.1`,
`libcontext.so.1`, `libnfc.so.1`, `libtracelog.so.1`, `libbacktrace.so.1`,
plus `libexpat.so.2`, `libfreetype.so.1`, `libz.so.2`, `libsqlite3.so.1`,
`libxml2.so.1`, `libxslt.so.2`, `libexif.so.1`.

These come from the OS (`/proc/boot`, `/lib`, `/usr/lib`) and are the real
"Android-on-QNX" surface.

## 4. HAL modules (device → QNX bridge)

| module | QNX service behind it |
|---|---|
| `audio.primary`, `audio_policy` | `libasound.so.2`, `libaudio_manager.so.1` |
| `camera` | `libcamapi.so.1`, `libcsm.so.1`, PPS, `libhwplatform` |
| `gps` | `liblocation_manager.so.1`, PPS |
| `bluetooth` | `libbtapi.so.1`, PPS, `libforensics` |
| `sensors` | PPS |
| `gralloc.Adreno` | `libscreen.so.1`, `libgralloc_screen`, `libimg`, `libhwplatform`, `libGLESv1_CM` |
| `hwcomposer` | `libhwcwindow`, `libframebuffer_screen`, `libEGL` |
| `keystore` | `libkeystore_binder`, `libcrypto` |
| `power`, `local_time` | none (pure) |

## 5. Reuse verdict

| component | reusable for A11? |
|---|---|
| `native/sbin/android_launcher`, `adbd` | yes (QNX-side launcher) |
| `libbionic.so`, `libc.so` shim | only the *pattern*; A11 needs its own |
| HAL modules + gralloc/hwc | no — built against 4.3 ABI; recompile against the same QNX libs |
| Android framework/system_server | no — A11 must be rebuilt |
| `init.cfg` structure | yes as a template |
| `.bar`/capability/installer machinery | yes, unchanged |

## 6. Gate ladder (nothing is replaced until gate 5)

0. valid bar installs, `appassets` resolves it
1. probe runs in `android_player` context
2. our resmgr attaches `/dev/binder` in that context
3. our servicemanager answers one transaction from a client
4. our zygote + system_server run as a **parallel namespace**
5. autolaunch/registry points at the new namespace (reversible)
