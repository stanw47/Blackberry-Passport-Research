# A11 player exhaustive contract map - combined document

This file is the complete deliverable: the main contract narrative
plus every per-file appendix (A-E). Appendix A lists every 4.3 player
package file/link; Appendix D lists every A11 player file. The main
narrative explains the deficiencies, not-needed files, QNX/hardware
contract, and the correct replacement architecture.

---

# A11 player exhaustive contract map (4.3 -> A11)

Status: static per-file dissection complete; dynamic behavior items are listed
explicitly in section 10. This document is the map we should have built before
changing anything. It is backed by complete per-file appendices A-E and the
machine-readable TSVs in `notes/inventory/`.

## 0. Scope and method

### What was examined

- The full stock 4.3 player package from
  `recon/passport-runtime-4.3/passport_player43.tar.part-00` +
  `part-01` (combined 169,441,280 bytes; 1,143 tar entries: 1,091 files,
  48 directories, 1 symlink, 3 hard links).
- The live player package inventory manifest:
  `recon/passport-runtime-4.3/player43.manifest.md5` (1,179 entries; 1,172
  present with exact MD5; 7 media files differ in content only).
- The 4.3 runtime data trees:
  - `passport_appdata_android.tar` (157 file/symlink entries: 80 files, 77
    symlinks);
  - `passport_var_android.tar` (5 files; AutoRoot getroot rcfs payload).
- The A11 lean runtime trees:
  - `tools/a11-player/art/out/container/top` (630 files, 236,228,252 bytes);
  - `tools/a11-player/art/out/container/root` (361 files, 164,071,540 bytes).
- The generated dependency maps:
  - `recon/player-map/inventory.tsv` (kind + SHA-256);
  - `elf-deps.tsv` (241 ELF NEEDED edges);
  - `apk-packages.tsv` (65 4.3 APK packages);
  - `init-services.md` (12 init services, 5 section triggers);
  - `hal-contracts.md` (13 HAL modules and their QNX dependencies);
  - `external-surface.md` (73 /dev paths, 29 PPS objects, properties);
  - `policy-surface.md` (authman `android_player`, sys.res, no SELinux);
  - `resmgr-shrimp.md` (`android_resmgr`, `shrimp`);
  - `undefined-boundary.tsv` (989 symbols with no Android provider);
  - `replacement-contract.md`, `completeness.md`, `REPORT.md`.
- The actual 4.3 tree extracted to a local review directory for file-type,
  size, symlink, and hard-link inspection.

### Generated exhaustive tables

| Appendix | Content | Rows | File |
|---|---|---|---|
| A | Every 4.3 player package file/link, with role, QNX/HW dependency, A11 counterpart, disposition | 1,095 | `notes/a11-player-appendix-4.3-package.md` |
| B | 4.3 player appdata files/symlinks | 157 | `notes/a11-player-appendix-4.3-appdata.md` |
| C | AutoRoot `/var` getroot rcfs payload | 5 | `notes/a11-player-appendix-4.3-var.md` |
| D | Every A11 player file, with role, QNX/HW, 4.3 counterpart, disposition | 991 | `notes/a11-player-appendix-a11.md` |
| E | A11 integration/deployment scripts | 32 | `notes/a11-player-appendix-integration.md` |

Machine-readable equivalents:
`notes/inventory/4.3-player-package.tsv`,
`4.3-player-appdata.tsv`, `4.3-player-var.tsv`,
`a11-player.tsv`, `a11-integration.tsv`.

Generator:
`tools/a11-player/art/build_exhaustive_contract.py`.

## 1. Executive findings

1. The 4.3 player is **not a normal Android container**. The dependency map
   proves it is AOSP 4.3 recompiled against QNX: 241 ELFs, all ELFCLASS32;
   234/241 need `libc.so.3`; 238 need `libbionic.so`; 233 need `libcpp-ne.so.4`;
   234 need `libslog2.so.1`; 40 QNX libraries are referenced but not shipped in
   the dump; 989 symbols have no Android provider.
2. The 4.3 package contains **1,095 file/link entries**: 241 ELF, 94 `.odex`,
   65 APK, 29 JAR, 666 other data/config. 48 directories. The full file list is
   Appendix A.
3. The A11 tree contains **991 files**: 522 shared libraries, 28 JARs,
   24 `.art` + 24 `.oat` + 24 `.vdex`, 16 APKs, 5 scripts, 348 other files.
   The full file list is Appendix D.
4. Disposition counts from the classifier:
   - 4.3: **632 KEEP-FALLBACK**, **363 KEEP-GAP**, **44 REPLACE-A11**,
     **36 KEEP-DONOT**, **19 KEEP-CONTRACT**, **1 ROOT-KEEP**.
   - A11: **899 A11-CORE**, **49 A11-GAP**, **31 A11-OPT**,
     **7 A11-LEGACY**, **5 A11-INTEG**.
5. The correct architecture is the repo's Gate 4: keep the stock shell/card,
   `android_launcher`, stock `init`/`init.cfg`, factory restart/start scripts,
   QNX daemons, AutoRoot/btool, and 4.3 fallback. Run A11 as a parallel/
   on-demand runtime behind the stock card. **Do not replace the stock init,
   app_process, android_launcher, or the QNX-side libs.**
6. The recent in-place experiment violated that guardrail. It replaced
   `/system/bin/init`, `app_process`, `bootanimation`, and 4.3 libs, and broke
   the QNX daemon/pathtrust/root chain. The live device fell to the minimal
   dev-mode boot (6 processes; no launcher/PPS/root; `__root` EPERM). A v4
   reflash is required to restore a full stock/rooted boot.
7. Static file mapping is now exhaustive. The remaining unknowns are dynamic:
   PPS message direction/schema, HWC/gralloc and input behavior, HAL hardware
   behavior, app install/launch, CA trust, installer/Apk2Bar end-to-end, and
   memory/long-run behavior. These are listed in section 10 and must be closed
   with live tests, not guessed.

## 2. 4.3 player package: complete layout and contract

### 2.1 Package layout

```
/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/
  META-INF/                MANIFEST.MF, AUTHOR/RDK signatures (stock BAR/trust)
  native/
    init.cfg               27,835 B; 710-line AOSP 4.3 init.rc derivative
    blackberry-tablet.xml  package descriptor, actions, permissions
    sbin/android_launcher  18,056 B; QNX player bootstrap
    sbin/adbd              78,796 B
    scripts/               19 factory lifecycle/diagnostic scripts
    system/                AOSP 4.3 userland
      bin/ 68   lib/ 181   app/ 129   framework/ 59   etc/ 236
      fonts/ 54 media/ 214 usr/ 40 tts/ 12 xbin/ 2 native/ 6
  public/                  store icon/splash
```

### 2.2 Directory counts (actual tar, files only)

| Subtree | Entries | Role |
|---|---:|---|
| `native/system/bin` | 68 | 4.3 Android/QNX binaries (init, app_process, daemons, toolbox) |
| `native/system/lib` | 181 | 4.3 Android/QNX libs, 13 HALs, graphics/audio/camera/crypto, Dalvik |
| `native/system/app` | 129 | 65 APKs + 64/65 odex (4.3 system apps) |
| `native/system/framework` | 59 | 29 jars + 29/30 odex + framework-res |
| `native/system/etc` | 236 | 19 permission XML, 204 CA certs, media/network/security config |
| `native/system/fonts` | 54 | 4.3 fonts |
| `native/system/media` | 214 | 207 audio/ringtones/notifications + 7 other media assets |
| `native/system/usr` | 40 | ICU, keylayout/keychars/idc, zoneinfo, BMD data |
| `native/system/tts` | 12 | Pico TTS data |
| `native/system/xbin` | 2 | `btool` (AutoRoot), `dexdump` |
| `native/system/native/lib` | 6 | QNX `libc/libdl/libm/libstdc++/libstlport/libthread_db` |
| `native/scripts` | 19 | factory scripts |
| `native/sbin` | 2 | `adbd`, `android_launcher` |
| `META-INF` | 5 | BAR manifest/signatures |
| `public` + package images | 61 | icon/splash/bucket assets |

### 2.3 File kinds

| Kind | Count | Meaning |
|---|---:|---|
| ELF | 241 | All ELFCLASS32 ARM; QNX-recompiled Android/QNX binaries |
| `.odex` | 94 | 4.3 Dalvik optimized dex; not needed by A11 ART |
| APK | 65 | 4.3 system apps |
| JAR | 29 | 4.3 framework/app command jars |
| Other | 666 | configs, fonts, media, certs, images, scripts, symlinks |

### 2.4 Launch lifecycle (proven from binaries/logs)

```
navigator/card -> /pps/services/launcher/control
  msg::start
  dat::sys.android.gYABgKAOw1czN6neiAT72SGO.ns,ORIENTATION=0
  id::blah
-> sbin/android_launcher
   setgroups/setregid/setreuid -> 800
   creates /data and /system symlinks, build.prop
   forks scripts/restart-android-core-wrapper.sh
   waits for the daemon launcher script
   exec /system/bin/init android_core
-> restart-android-core-wrapper.sh -> restart-android-core.sh
   kill-android-core.sh, start-android-core.sh
-> start-android-core.sh, in order:
   lowmemorykiller -> /dev/android/lowmemorykiller
   android_resmgr  -> /data, /dev/android/{data,system,eventfd,sd,extsd}
   epolld          -> /dev/android/epoll
   logd            -> /dev/log/{main,system,events,radio}
   binder          -> /dev/binder (userspace resmgr, protocol 7)
   shrimp          -> optional debug/PPS
-> /system/bin/init reads native/init.cfg:
   console, adbd, servicemanager, zygote/app_process, drmserver,
   mediaserver, bootanimation, installd, keystore, dumpstate,
   flashlog, dumplog
   SurfaceFlinger is started by system_server, not init
-> zygote -> system_server -> apps
```

Live failure evidence:
- `android_launcher` logged `Fatal: daemon launcher script failure,
  status=0x100` after our A11 lib overwrites broke the QNX daemons.
- After a failed player death, the `sys.android.shell` handler stayed warm;
  later taps only re-sent `msg:start` to the existing handler and created a new
  card window. No new `android_launcher` was forked. Closing the card does not
  necessarily terminate the handler; a full app close or reboot is needed.

### 2.5 init.cfg services and triggers

| Service | Binary | Args/notes |
|---|---|---|
| console | sh | disabled |
| adbd | adbd | disabled; socket adbd |
| servicemanager | servicemanager | critical; restart zygote/media/drm |
| zygote | app_process | `-Xzygote /system/bin --zygote --start-system-server` |
| drm | drmserver | user/group drm |
| media | mediaserver | audio/camera/inet/net_bt groups |
| bootanim | bootanimation | graphics; disabled oneshot |
| installd | installd | installd socket |
| keystore | keystore | `/data/misc/keystore` |
| dumpstate | dumpstate | disabled oneshot |
| flashlog | logcat | `-f /data/log/flash.log -v time -r 256 -n 4` |
| dumplog | logcat | `-X -v brieftid` |

Section triggers: `on init` (line 20), `on post-fs` (146), `on post-fs-data`
(174), `on boot` (364), `on nonencrypted` (523).
`system_init.startsurfaceflinger=1`; the `service surfaceflinger` block is
commented out, so system_server starts SurfaceFlinger.

### 2.6 Factory scripts (native/scripts)

`restart-android-core-wrapper.sh`, `restart-android-core.sh`,
`start-android-core.sh`, `kill-android-core.sh`, `launch-android.sh`,
`launch-app.sh`, `stop-android.sh`, `clean-android-core.sh`,
`android-player-cmd.sh`, `reboot-android.sh`, `kill-android-apps.sh`,
`ps-android-core.sh`, `ps-android-apps.sh`, `ls-oom-adj.sh`,
`ap-startup-peak-mem-usage.sh`, `capture-logs.py`, `logs_minimal.txt`,
`restore-callback.sh`, `restore-cleanup.sh`.
All are `KEEP-CONTRACT`/`KEEP-FALLBACK`; the restart/start/kill/launch scripts
are **do not replace**. See Appendix A.

## 3. QNX / hardware contract

### 3.1 QNX OS libraries referenced but not shipped (40)

`libslog2.so.1`, `libc.so.3`, `libm.so.2`, `libcpp-ne.so.4`,
`libsocket.so.3`, `libpps.so.1`, `libscreen.so.1`, `libexpat.so.2`,
`libnbutil.so.1`, `libimg.so.1`, `libaudio_manager.so.1`,
`libfreetype.so.1`, `libforensics.so.1`, `libcsm.so.1`,
`liblocation_manager.so.1`, `libmmrndclient.so.1`, `libstrm.so.1`,
`libPushService.so.1`, `libsqlite3.so.1`, `libz.so.2`, `libasound.so.2`,
`libbtapi.so.1`, `libcamapi.so.1`, `libexif.so.1`, `libcontext.so.1`,
`libnfc.so.1`, `libtrackpad_converter.so.1`, `libclipboard.so.1`,
`libbb_a11y_rt.so.1`, `libbb_a11y_at.so.1`, `libtracelog.so.1`,
`libinput_client.so.1`, `libinput_utilities.so.1`, `libgeo_search.so.1`,
`libVoiceServices.so.1`, `libresarb.so.1`, `libbacktrace.so.1`,
`libsensor.so.1`, `libxml2.so.1`, `libxslt.so.2` (see
`recon/player-map/REPORT.md`).
They come from `/proc/boot`, `/lib`, `/usr/lib`; A11 cannot replace them with
Android bionic copies. A11's `shim/`, `syslib/`, `stubs/`, `a11artprobe`, and
`a11dispd` must link against the same OS ABI.

`native/system/native/lib` in the 4.3 package contains the QNX bridge copies:
`libc.so`, `libdl.so`, `libm.so`, `libstdc++.so`, `libstlport.so`,
`libthread_db.so`. These are `KEEP-DONOT`; A11 must use the OS copies.

### 3.2 HAL modules and QNX services

| 4.3 HAL module | QNX service/library behind it |
|---|---|
| audio.primary.default | `libasound.so.2`, `libaudio_manager.so.1` |
| audio_policy.default | `libaudio_manager.so.1` |
| bluetooth.default | `libbtapi.so.1`, `libforensics.so.1`, PPS |
| camera.default | `libcamapi.so.1`, `libcsm.so.1`, PPS, `libhwplatform` |
| gps.default | `liblocation_manager.so.1`, PPS |
| gralloc.Adreno/SGX/default | `libscreen.so.1`, `libgralloc_screen.so`, `libframebuffer_screen.so`, `libimg.so.1`, `libhwplatform` |
| hwcomposer.default | `libhwcwindow.so`, `libframebuffer_screen.so`, `libEGL.so` |
| keystore.default | `libkeystore_binder.so`, `libcrypto.so` |
| local_time.default | none (pure) |
| power.default | none (pure) |
| sensors.default | PPS |

A11 has 49 `stubs/*.so` (EGL/GLES/media/HAL placeholders). These are
**A11-GAP**: they do not implement the device HAL behavior above. First app
launch may work for a pure-Java app without camera/audio/BT, but SkyTube/
Telegram media/network/audio require the QNX HAL path.

### 3.3 Screen / window / input

- Stock shell creates card group `<shell-pid><app-dname>`; window
  `SCREEN_PROPERTY_ID_STRING` = shell dname.
- `libframebuffer_screen.so` creates the player framebuffer child window:
  group `pb-android-player-application-window`, ID `android.framebuffer`.
- `libandroid_servers.so` exposes `joinWindowGroup`/`leaveWindowGroup`:
  `screen_join_window_group(fb_window, group_name)` where `group_name` is the
  shell's card group from `/pps/services/android/control`.
- `libhwcwindow.so` wraps the already-joined window/context; HWC/gralloc
  renders into it. A foreign child window is not the same surface; the
  hardware test showed child joins returning 0 but only the stock card visible.
- Input: `libinput` uses `screen_notify(ctx, SCREEN_NOTIFY_EVENT, ...)` and
  `screen_get_event`; shell `windowActive`/`windowInactive`.
- A11 `a11dispd` must create/use its framebuffer window and join the shell
  card group; `A11_CHILD_GROUP`/player mode is the current partial
  implementation. This is a critical gap.

### 3.4 PPS / lifecycle

- `/pps/services/launcher/control`: navigator -> launcher
  `msg::start dat::sys.android...ns`.
- `/pps/services/android/status?wait,delta`: `state`, `initializing`,
  `fullscreen`, `mode`, `AP died`, `windowActive`, `windowInactive`,
  `windowAngle`, `rotateEffect`, `orientationCheck`.
- `/pps/services/android/control?wait`: shell -> player
  `msg=launch`, `android_uri`, `pid`, `angle`, `group_name`.
- `/pps/services/navigator/control`: invoke/close/orientation events.
- Shell keys include `invokeTarget`, `android_uri`, `angle`, `group_name`,
  `removeBadge`, `windowActive`, `orientationDone`, `cardChildOpened`,
  `cardChildClosed`, `SWIPE_START`, `SWIPE_DOWN`, `back`, `orientation`,
  `AP died`, `windowClose`, `closeWindow`, `rotateEffect`, `windowAngle`,
  `screenshot`, `paymentSystemType`, `getExistingPurchasesType`,
  `orientationCheck`, `state`, `initializing`, `MODE`, `ANDROID_URI`,
  `ORIENTATION`, `id`, `msg`, `res`.

Live failure evidence: status stuck at `state::initializing`; no
`/pps/services/android/control`; `a11dispd` logged `player control open retry
errno=2` forever.

### 3.5 authman / root / trust

- `android_player` capability in `/etc/authman/sys.acl`; `sys.res` is
  `deny *` / `allow sys.android.gYABgKAOw...ns`.
- AutoRoot v4 btool runs from the launcher chain and applies:
  `/proc/boot/pathtrust !/accounts/devuser/rootdata/launcher_patcher`,
  `!/base/bin/mod_nvram`, `!/base/bin/__root`; restarts sshd; posts the
  "rooted" notification; sets `/var/android` ACLs; runs
  `/var/addons/*/init/start.sh` as root.
- `/base/bin/__root` fails with `Operation not permitted` when btool has not
  run. The device currently shows exactly that.
- Replacing a trusted player binary with a new inode/content can be denied by
  pathtrust; mark the path (`/proc/boot/pathtrust !/path`) only as a
  validation fallback. The correct path is not to replace stock init/assets.
- A11 runs under the stock `android_player` container/perimeter; a new
  namespace would need an rcfs overlay of `sys.res` (the `/base` wall).

### 3.6 Installer / catalog

- `.bar` is a zip; `META-INF/MANIFEST.MF` is authoritative; every non-exempt
  asset listed with a digest.
- Unsigned installer: `sud.cfg [installer] module=unsigned`.
- Install job: `/pps/system/installer/upd/current/job.<name>` with
  `action::install_apk` + unpacked BAR, or `action::install` + `.bar` path,
  `extras::`.
- Apk2Bar creates the factory card; A11 `a11_registrar.sh` answers
  `apk::create_manifest` via `$ANDROID_DATA/a11_manifest_request/response`.
- Prepared-BAR install worked for MapProbe18 (`result::success`,
  registeredapps/navigator entry). The APK-card/A11-registrar path for
  SkyTube/Telegram is not yet end-to-end proven under A11.

## 4. A11 inventory and target mapping

### 4.1 A11 file counts

| Tree | Files | Bytes | Contents |
|---|---:|---:|---|
| `top` | 630 | 236,228,252 | `a11artprobe`, `a11dispd`, `a11shell`, 5 scripts, 28 jars, `libart.so`, `shim`, `libs`, `androidlibs`, `syslib`, `servlibs`, `stubs`, `apexroot`, `perm` |
| `root` | 361 | 164,071,540 | `app` (6), `priv-app` (9), `framework` (2), `etc` (45), `fonts` (257), `i18n` (1), `tzdata` (4), `system_ext` (2), `data` (35) |
| total | 991 | 400,299,792 | |

A11 kinds: 522 `.so`, 348 other files, 28 `.jar`, 24 `.art` + 24 `.oat` +
24 `.vdex`, 16 `.apk`, 5 scripts. A11 disposition: 899 CORE, 49 GAP
(stubs), 31 OPT, 7 LEGACY, 5 INTEG. Full list Appendix D.

### 4.2 Directory-to-target map

| A11 source | Target in an A11 player namespace / player tree | 4.3 contract counterpart | Status |
|---|---|---|---|
| `top/a11artprobe` | A11 runtime host (`app_process`-equivalent, not stock init) | 4.3 `app_process`/zygote/system_server | CORE; not a drop-in |
| `top/a11dispd` | A11 display/input/player daemon | 4.3 `bootanimation`/SurfaceFlinger/HWC/input | CORE; group join gap |
| `top/a11shell` | optional shell/navigator shim | 4.3 `navigatorshell` | LEGACY; do not use with stock shell |
| `top/*.sh` | integration scripts | 4.3 restart/start/launch scripts | CORE/INTEG/OPT |
| `top/*.jar` | `/system/framework` / A11 bootclasspath | 4.3 framework/services/ext/telephony/voip | CORE |
| `top/libart.so` | A11 ART | 4.3 Dalvik/ART (`libdvm` etc.) | CORE |
| `top/shim/*` | A11 bionic/QNX shim | 4.3 `libbionic.so`/QNX libc pattern | CORE |
| `top/libs/*` | A11 ART/runtime libs | 4.3 `system/lib` | CORE |
| `top/androidlibs/*` | A11 Android system libs | 4.3 `system/lib` | CORE/partial |
| `top/syslib/*` | A11 binder/utils/cutils/log bridge | 4.3 same names; **do not overwrite 4.3 daemon copies** | CORE; QNX ABI caution |
| `top/servlibs/*` | A11 system_server/HAL libs | 4.3 system libs | CORE/partial |
| `top/stubs/*` | A11 HAL/EGL/GLES/media stubs | 4.3 HAL modules | GAP (49 files) |
| `top/apexroot/*` | `/system/apex` core jars/ART | 4.3 core/framework/ART | CORE |
| `top/perm/*` | `/system/framework/perm` | 4.3 permission config | CORE |
| `root/app/*` | `/system/app` | 4.3 system apps | CORE/OPT |
| `root/priv-app/*` | `/system/priv-app` | 4.3 system apps | CORE |
| `root/framework/*` | `/system/framework` resources | 4.3 `framework-res.apk` | CORE |
| `root/etc/*` | `/system/etc` | 4.3 etc/permissions/security | CORE/partial |
| `root/fonts/*` | `/system/fonts` | 4.3 fonts | CORE |
| `root/i18n/*` | `/system/i18n` | 4.3 `usr/icu` | CORE |
| `root/tzdata/*` | `/system/tzdata` | 4.3 `usr/share/zoneinfo` | CORE |
| `root/system_ext/*` | `/system/system_ext` | 4.3 system_ext absent | CORE |
| `root/data/*` | `/data/a11` seed | 4.3 appdata | OPT/seed |

### 4.3 A11 app set

- `root/app`: `A11Home` (home/harness, CORE for AMS Home), `CertInstaller`
  (CORE/optional), `ExtShared` (CORE/optional), `KeyChain` (CORE/optional),
  `MapProbe` (OPT test), `A11Home.apk.old` (LEGACY).
- `root/priv-app`: `PermissionController` (required by framework),
  `SettingsProvider` (required), `MediaProviderLegacy` (partial),
  `ExternalStorageProvider`, `PackageInstaller`, `Shell`,
  `NetworkPermissionConfig`, `LineageSettingsProvider`, `ExtServices`
  (manifest-only stub; required `config_servicesExtensionPackage`).
- Missing vs 4.3: no `SystemUI`, no `Settings` app, no 4.3 launcher/contacts/
  calendar/telephony/media apps; the stock shell/card is the UI. Some of these
  are intentional (QNX/stock), some are gaps (SystemUI/notifications).

### 4.4 A11 config/security gaps

- `root/etc` has `permissions/` (25 XML) and `sysconfig/` (7 XML), `fonts.xml`,
  `public.libraries.txt`, `sanitizer.libraries.txt`,
  `vndkcorevariant.libraries.txt`.
- **No `root/etc/security/cacerts`** in the lean A11 root. 4.3 ships 204 CA
  certs (`system/etc/security/cacerts/*.0`) plus `otacerts.zip` and
  `mac_permissions.xml`. A11 TLS/OTA trust is therefore a gap; copy a CA
  bundle or verify Conscrypt's roots.
- No A11 `etc/security/mac_permissions.xml`; A11/QNX uses authman, not SELinux
  (policy-surface confirms 4.3 had no SELinux policy either).
- No A11 `usr/keylayout`/`keychars`/`idc`; A11 `a11dispd`/QNX input handles
  touch, but physical keyboard/remote mappings are a gap.

### 4.5 A11 integration scripts (Appendix E)

| Script group | Disposition | Meaning |
|---|---|---|
| `control_relay.sh`, `a11_on_demand.sh` | A11-CORE | Correct parallel/on-demand path: root relay reads stock control, writes `/dev/shmem/a11_{launch_uri,group_name}`, starts A11 as devuser. |
| `a11_registrar.sh`, `a11_sync_cards.sh` | A11-INTEG | Stock installer/Apk2Bar manifest handoff; allow-list card staging. |
| `run_zygote.sh` | A11-CORE | A11 environment/zygote; devuser/on-demand. |
| `a11_player_start.sh`, `install_player_hook.sh`, `uninstall_player_hook.sh` | A11-LEGACY | In-place player wrapper; **do not use** in the correct stock-init architecture. |
| `map_a11_player.sh`, `restore_player_libs.sh`, `fix_a11_init.sh`, `a11_init_player.sh`, `finish_player_hook.sh`, `rewrite_hook.sh` | A11-LEGACY | In-place experiment/recovery; not final. |
| `mark_a11_tree.sh`, `install_pathtrust_addon.sh`, `add_pathtrust.sh`, `check_pathtrust.sh`, `mark_check_pathtrust.sh` | A11-SUPPORT | pathtrust marks for modified player binaries; only for the in-place experiment. |
| `a11_boot.sh`, `a11_incoming.sh`, `a11_restore_43.sh`, `a11boot_start.sh` | A11-OPT | Headless dev/staging/restore/AutoRoot addon; not the final card path. |

## 5. Deficiency matrix

| # | Deficiency | 4.3 contract/files | A11 current file(s) | Evidence | Fix / gate |
|---|---|---|---|---|---|
| 1 | Stock init/root chain replaced | `native/system/bin/init`, `android_launcher`, restart/start scripts, `xbin/btool`, pathtrust | in-place `init` shell script; `a11artprobe` at `app_process`; pathtrust addon | `__root` EPERM; minimal boot; `android_launcher Fatal status=0x100` | Reflash v4; restore stock init/root; never replace; run A11 parallel/on-demand |
| 2 | QNX daemon libs overwritten | `system/lib/libbionic.so`, `libbinder`, `libutils`, `libcutils`, `liblog`, QNX bridge libs; 6 QNX libs in `system/native/lib` | A11 libs installed into `system/lib` | daemon launcher exit 1; restored 4.3 libs fixed daemons | Keep 4.3 libs untouched; A11 libs in `system/lib/a11` or A11 tree; LD order |
| 3 | PPS status/lifecycle incomplete | `android/status`, `android/control`, `navigator/control`; state/initializing/AP died/windowActive/group_name | `a11dispd` control reader; A11 init wrote `state::running` | status stayed initializing; `a11dispd` errno 2 retries | Implement full state/AP/window transitions; live capture stock 4.3 schema |
| 4 | Screen/window/group join | `libframebuffer_screen` group `pb-android-player-application-window`, ID `android.framebuffer`; `libandroid_servers.joinWindowGroup(group_name)`; HWC | `a11dispd` player mode/child group; software renderer | child overlay tests: join rc=0 but only stock card visible | Use player framebuffer window/group join; test real shell `group_name`; no foreign overlay |
| 5 | Input/keylayout | `libinput` screen_notify/get_event; `usr/keylayout`, `keychars`, `idc`; windowActive | `a11dispd` MTOUCH/input; A11Bridge injectTouch | dev touch works; shell focus/keyboard/remote unverified | Map/fix input contract; test card focus, keyboard, touch |
| 6 | HALs / hardware | 13 `hw/*` HALs + QNX libs (audio/camera/GPS/BT/sensors/gralloc/HWC/keystore/power) | 49 `stubs/*` (A11-GAP); QNX OS libs not shipped | static HAL deps; no device behavior test | Recompile/implement HALs against QNX libs or keep stock 4.3 for those; test SkyTube audio/network |
| 7 | CA trust store | 204 `system/etc/security/cacerts/*.0` + `otacerts.zip` | A11 root `etc` has no `security/cacerts` | A11 root etc listing | Copy CA bundle or verify Conscrypt roots; test TLS |
| 8 | System/app model | 65 4.3 APKs; 29 framework jars; `init.cfg` services; `installd`/keystore/media/drm | 16 A11 APKs; 28 A11 jars; A11Bridge/PM; no A11 installd/keystore/media/drm | A11 boot reaches Home; SkyTube/Telegram not end-to-end | A11 PM/app launch tests; add A11 services or keep stock/QNX; Gate 2/4 |
| 9 | Installer/Apk2Bar | stock installer, `META-INF`, `install_apk`/`install`, `Apk2Bar` | `a11_registrar.sh`, `a11_sync_cards.sh`, prepared-BAR path | MapProbe18 prepared BAR success; APK card path unproven | Test SkyTube/Telegram through stock installer + A11 registrar/PM |
| 10 | Telephony/network/storage | `rild`/`r`, `libqnxlocationservice`, `libnetutils`, `ppp`, `wifi`, `bluetooth` | A11 stubs/QNX; no A11 vold/netd/telephony | maps; no device test | Keep QNX; A11 network/storage path; test |
| 11 | Memory/process | lowmemorykiller/oom_adj/lmkd; 3 GB | A11 ~1.8 GB; dual runtime OOM; lean profile | parity notes; prior tests | Stop 4.3 core with factory script; lean A11; guard; Gate 4 |
| 12 | Warm shell handler/dead player | `sys.android.shell` handler persists after player death; navigator `msg:start` reuse | A11 probe died; no new `android_launcher` | 12:22/12:26 logs: only card window, no launcher start | Cold close/reboot; supervisor/restart contract; test |
| 13 | A11-only names/trust | pathtrust/permissions/manifest | A11 tree under `/accounts`/`system/lib/a11`; pathtrust marks only experiment | in-place file/inode issues | Keep stock; install via installer/BAR for trusted assets; add pathtrust only as validation |
| 14 | App compatibility/API | 4.3 API 18/Dalvik; legacy storage/permissions | A11 API 30/ART; modern PM | SkyTube legacy/Telegram not yet run | Test APK minSdk/ABI/storage/permissions; Gate 2 |

## 6. Not-needed / removable map

Do **not** delete stock 4.3 files until Gate 5. The stock player is the
fallback, root provider, and QNX daemon owner. "Not needed by A11" means the
A11 runtime can run without that file; it does not mean it is removable now.

### 6.1 4.3 files not needed by A11 (keep stock until Gate 5)

- **Dalvik/BCC/LLVM**: 13 `libdvm/libbcc/libLLVM/...` libs, `dalvikvm`,
  `dexopt`, `abcc`, `dexdump`, 94 `.odex` files. A11 uses ART/`a11artprobe`.
- **4.3 system apps**: 64 system apps not in the A11 lean set (browser,
  contacts, calendar, email, gallery, camera, Bluetooth/NFC/telephony apps,
  Amazon/GSF/vending, legacy launchers/wallpapers, etc.). A11 uses its 16-app
  lean set; the stock shell/card is the UI.
- **4.3 media**: 214 media files (207 audio/ringtone/notification `.ogg`
  files plus 7 other media assets) and boot animation assets; A11 does not
  ship bootanimation/ringtones.
- **4.3 legacy JNI/media/telephony/BT/NFC/TTS/browser/video libs**: 52
  media/audio/camera + 13 JNI/media + 13 browser/browser-engine + 9
  graphics/IME JNI + 5 video editor + TTS libs; A11 uses its own stubs/QNX
  path or does not need them.
- **4.3 fonts**: 54; A11 root fonts has 257.
- **4.3 shell/toolbox utilities**: 42; A11/QNX shell handles.
- **4.3 TTS**: 12 Pico files.
- **4.3 package/store assets**: 61 icons/splashes/bucket images; the stock
  card keeps its own; an A11 BAR would need new assets.
- **4.3 input keymaps**: 35; do not drop until A11 keyboard/remote input is
  proven; QNX input may cover touch only.
- **4.3 CA certs**: 204; **do not drop**; A11 needs a CA bundle (gap).
- **4.3 framework/app command jars**: 17; A11 uses its own tools/Bridge.
- **4.3 `.odex`**: 94; never used by A11 ART.

### 6.2 A11 files optional/legacy

- `top/a11shell`: alternative shell/navigator shim; not used with the stock
  shell/card; child overlay failed. LEGACY.
- `root/app/A11Home/A11Home.apk.old`: stale APK backup. LEGACY.
- A11 `root/data` backups (`.a11bak`, `.bak`, `.bak2`, `.old`, `.new`):
  stale seed data. LEGACY.
- `root/app/MapProbe`: test app, not a user deliverable. OPT.
- `a11_boot.sh`, `a11_incoming.sh`, `a11_restore_43.sh`, `a11boot_start.sh`:
  dev/staging/restore/AutoRoot addon; not the final card path. OPT.
- In-place scripts (`a11_player_start.sh`, `map_a11_player.sh`,
  `restore_player_libs.sh`, `fix_a11_init.sh`, `a11_init_player.sh`,
  pathtrust mark scripts): validation/recovery only. LEGACY/SUPPORT.
- A11 `stubs/*` (49): not optional for hardware parity; GAP.

## 7. QNX/hardware evidence and A11 mapping table

| Layer | 4.3 package evidence | A11 asset | Status |
|---|---|---|---|
| QNX libc/C++/socket/slog2/pps | 40 absent libs; all ELFs | `shim/libqnxbind`, `a11artprobe`, QNX OS libs | A11 must link same OS ABI |
| QNX Android daemons | 6 binaries + `start-android-core.sh` | none (stock) | keep stock; do not overwrite libs |
| binder resmgr | `system/bin/binder` protocol 7; `/dev/binder` | `syslib/libbinder`, A11 framework | stock binder required |
| android_resmgr | `system/bin/android_resmgr`; /dev/android/* | none | stock |
| Screen | `libframebuffer_screen`, `libhwcwindow`, `libandroid_servers.joinWindowGroup`, shell group | `a11dispd` player mode | partial/gap |
| input | `libinput`, `usr/keylayout` 35 files | `a11dispd` input/injectTouch | partial |
| audio/camera/GPS/BT/sensors | 13 HALs + QNX libs | 49 stubs | gap |
| keystore | `keystore`, `libkeystore_binder`, `keystore.default` | A11 no keystore | gap |
| telephony/RIL | `rild`, `r`, `libqnxlocationservice`, `rild` | QNX; A11 not | keep QNX |
| root/pathtrust | `btool`, `/proc/boot/pathtrust`, `__root` | stock only | keep stock |
| installer/catalog | `META-INF`, `install_apk`, `Apk2Bar` | A11 registrar/PM | partial |

## 8. Correct implementation plan (contract-faithful)

1. **Recover the device**: v4 reflash/full power cycle; verify normal BB10
   home + rooted notification + `__root`. Do not attempt another in-place init
   replacement on the current broken tree.
2. **Freeze the stock contract**: keep `android_launcher`, `init`,
   `init.cfg`, restart/start/kill scripts, `btool`, QNX daemons, 4.3 libs,
   shell/card. Back up any file before any experiment.
3. **Stage A11 separately** under `/accounts/devuser/a11art` (or a proper
   A11 namespace/BAR if using the player spaces). Use the lean top/root; do
   not overwrite `system/lib` 4.3 daemon libs.
4. **Run A11 parallel/headless first**; verify system_server/Home/memory.
5. **On-demand card path**:
   - card tap -> stock shell/player/root chain; shell writes
     `/pps/services/android/control`;
   - root `control_relay.sh` reads `android_uri`/`group_name`, mirrors to
     `/dev/shmem/a11_launch_uri`/`a11_group_name`;
   - stop only the 4.3 runtime core with the factory stop script;
   - start A11 as devuser/player; `a11dispd` creates its framebuffer window
     and joins the shell card group;
   - A11 publishes `state::running`/AP/window state; A11Bridge installs the
     card APK and launches via AMS;
   - A11 root/tree trust via the stock installer/BAR or a documented
     pathtrust mark only if required.
6. **Test** MapProbe18, SkyTube Legacy, Telegram: install, launch, relaunch,
   touch/keyboard, network/storage/audio, CA/TLS, memory, long-run.
7. **Only after repeated passes** consider removing 4.3 runtime files
   (Gate 5). Keep the stock shell/card/QNX/root.

## 9. Current device state (evidence)

- `pidin info` booted `Nov 07 12:30:36`, **6 processes** total; no launcher/
  navigator/PPS/player; `/data/a11` absent; `/pps/services/android/status`
  absent.
- `__root` returns `Operation not permitted`; btool/root notification has not
  run.
- Earlier in-place run:
  - `android_launcher` log: `Fatal: daemon launcher script failure,
    pid=..., status=0x100` when A11 libs had overwritten 4.3 libs.
  - After restoring 4.3 libs, daemons ran; A11 probe aborted on
    `ANDROID_TZDATA_ROOT environment variable not set` / `A11-ABORT`.
  - After adding TZDATA/status, A11 `a11dispd` logged
    `player control open retry errno=2`; status stayed `state::initializing`.
  - Later taps did not start a new `android_launcher`; only the warm
    `sys.android.shell` handler created card windows.
- These are the failures the contract map above predicts: stock init/root,
  QNX libs, PPS/status/control, screen group join, and warm-handler lifecycle.

## 10. Dynamic/open items (must be closed by live tests)

1. Exact PPS message direction/schema for `android/status` and
   `android/control` (state, AP died, windowActive/Inactive, close,
   orientation, screenshot, group_name) — live capture with stock 4.3.
2. `libframebuffer_screen`/`joinWindowGroup` behavior with the real shell
   `group_name`; HWC/gralloc format/stride/rotation; 1440x1440 scaling.
3. Input contract: shell window focus, keyboard/keychars/keylayout, touch
   injection, pointer/remote.
4. HAL behavior: audio, camera, GPS, Bluetooth, sensors, keystore, power;
   which A11 stubs must become real QNX-linked modules.
5. App model: A11 PackageManager/installd/zygote/AMS; install/launch/relaunch
   for SkyTube Legacy and Telegram; storage/permissions/network.
6. CA/TLS trust: A11 root lacks `etc/security/cacerts`; verify Conscrypt roots
   or copy a CA bundle.
7. Installer/Apk2Bar/registrar: APK card install path end-to-end; A11 PM install
   from card; card catalog/navigator registration.
8. Memory/long-run: 3 GB, A11 ~1.8 GB; dual-runtime OOM; guard/trim.
9. Warm shell handler: cold-start/restart supervisor; ensure a dead A11 probe
   does not leave a loading card.
10. Root/pathtrust/trust: keep stock btool; only validation pathtrust marks;
    no init replacement.

## 11. Appendix index / evidence

- Appendix A: `notes/a11-player-appendix-4.3-package.md` (1,095 rows).
- Appendix B: `notes/a11-player-appendix-4.3-appdata.md` (157 rows).
- Appendix C: `notes/a11-player-appendix-4.3-var.md` (5 rows).
- Appendix D: `notes/a11-player-appendix-a11.md` (991 rows).
- Appendix E: `notes/a11-player-appendix-integration.md` (32 rows).
- TSVs: `notes/inventory/*.tsv`, including
  `4.3-player-directories.tsv` (48 directory entries).
- Generator: `tools/a11-player/art/build_exhaustive_contract.py`.
- Existing recon: `recon/passport-runtime-4.3/`, `recon/player-map/`,
  `notes/player-architecture-map.md`, `notes/stock-shell-player-contract.md`,
  `notes/a11-player-parity-and-cutover.md`,
  `notes/a11-player-full-contract-map.md`.

This document is the static exhaustive map. The dynamic items in section 10
are the remaining work; they must be tested on a clean rooted v4 boot with the
stock player/root chain preserved.


---

# Appendix A - complete 4.3 player package inventory

| Path | Type | Bytes | Kind | Role | QNX/HW | A11 counterpart | Disposition | Notes |
|---|---|---|---|---|---|---|---|---|
| public/native/icon.png | file | 2873 | other | BB10 package/store asset (icon.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| public/native/splash-landscape.png | file | 151167 | other | BB10 package/store asset (splash-landscape.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| public/native/splash-portrait.png | file | 145770 | other | BB10 package/store asset (splash-portrait.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| META-INF/AUTHOR.EC | file | 675 | other | BB10 BAR manifest/signature (AUTHOR.EC) | installer/Apk2Bar asset list + trust | A11 needs its own BAR/META-INF if packaged as a new player; current parallel runtime is not a BAR | KEEP-CONTRACT |  |
| META-INF/AUTHOR.SF | file | 176440 | other | BB10 BAR manifest/signature (AUTHOR.SF) | installer/Apk2Bar asset list + trust | A11 needs its own BAR/META-INF if packaged as a new player; current parallel runtime is not a BAR | KEEP-CONTRACT |  |
| META-INF/MANIFEST.MF | file | 212550 | other | BB10 BAR manifest/signature (MANIFEST.MF) | installer/Apk2Bar asset list + trust | A11 needs its own BAR/META-INF if packaged as a new player; current parallel runtime is not a BAR | KEEP-CONTRACT |  |
| META-INF/RDK.EC | file | 675 | other | BB10 BAR manifest/signature (RDK.EC) | installer/Apk2Bar asset list + trust | A11 needs its own BAR/META-INF if packaged as a new player; current parallel runtime is not a BAR | KEEP-CONTRACT |  |
| META-INF/RDK.SF | file | 176440 | other | BB10 BAR manifest/signature (RDK.SF) | installer/Apk2Bar asset list + trust | A11 needs its own BAR/META-INF if packaged as a new player; current parallel runtime is not a BAR | KEEP-CONTRACT |  |
| native/autolaunch.cfg | file | 0 | other | BB10 package descriptor/config (autolaunch.cfg) | launcher/appassets; perimeter/autolaunch | A11 BAR/namespace needs its own descriptor; stock player keeps this one | KEEP-CONTRACT |  |
| native/blackberry-tablet.xml | file | 18663 | other | BB10 package descriptor/config (blackberry-tablet.xml) | launcher/appassets; perimeter/autolaunch | A11 BAR/namespace needs its own descriptor; stock player keeps this one | KEEP-CONTRACT |  |
| native/default.cfg | file | 117 | other | BB10 package descriptor/config (default.cfg) | launcher/appassets; perimeter/autolaunch | A11 BAR/namespace needs its own descriptor; stock player keeps this one | KEEP-CONTRACT |  |
| native/icon.png | hardlink | 0 | other | BB10 package/store asset (icon.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK | ; hardlink->sys.android.gYABgKAOw1czN6neiAT72SGO.ns/public/native/icon.png |
| native/images/bucket_10/core_textselection_enabled.png | file | 1622 | other | BB10 package/store asset (core_textselection_enabled.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_base.png | file | 16792 | other | BB10 package/store asset (core_textselection_fcc_base.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_drag_handle.png | file | 859 | other | BB10 package/store asset (core_textselection_fcc_drag_handle.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_drag_handle_pressed.png | file | 859 | other | BB10 package/store asset (core_textselection_fcc_drag_handle_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_pressed.png | file | 19391 | other | BB10 package/store asset (core_textselection_fcc_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_tap_down.png | file | 923 | other | BB10 package/store asset (core_textselection_fcc_tap_down.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_tap_left.png | file | 2352 | other | BB10 package/store asset (core_textselection_fcc_tap_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_tap_right.png | file | 2271 | other | BB10 package/store asset (core_textselection_fcc_tap_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/core_textselection_fcc_tap_up.png | file | 934 | other | BB10 package/store asset (core_textselection_fcc_tap_up.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/ic_drag.png | file | 109 | other | BB10 package/store asset (ic_drag.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/ic_left.png | file | 2164 | other | BB10 package/store asset (ic_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_10/ic_right.png | file | 2128 | other | BB10 package/store asset (ic_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_enabled.png | file | 1720 | other | BB10 package/store asset (core_textselection_enabled.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_base.png | file | 20288 | other | BB10 package/store asset (core_textselection_fcc_base.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_drag_handle.png | file | 991 | other | BB10 package/store asset (core_textselection_fcc_drag_handle.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_drag_handle_pressed.png | file | 991 | other | BB10 package/store asset (core_textselection_fcc_drag_handle_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_pressed.png | file | 23353 | other | BB10 package/store asset (core_textselection_fcc_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_tap_down.png | file | 928 | other | BB10 package/store asset (core_textselection_fcc_tap_down.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_tap_left.png | file | 2668 | other | BB10 package/store asset (core_textselection_fcc_tap_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_tap_right.png | file | 2641 | other | BB10 package/store asset (core_textselection_fcc_tap_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/core_textselection_fcc_tap_up.png | file | 970 | other | BB10 package/store asset (core_textselection_fcc_tap_up.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/ic_drag.png | file | 110 | other | BB10 package/store asset (ic_drag.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/ic_left.png | file | 2511 | other | BB10 package/store asset (ic_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_12/ic_right.png | file | 2464 | other | BB10 package/store asset (ic_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_enabled.png | file | 1543 | other | BB10 package/store asset (core_textselection_enabled.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_base.png | file | 12532 | other | BB10 package/store asset (core_textselection_fcc_base.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_drag_handle.png | file | 706 | other | BB10 package/store asset (core_textselection_fcc_drag_handle.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_drag_handle_pressed.png | file | 706 | other | BB10 package/store asset (core_textselection_fcc_drag_handle_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_pressed.png | file | 14445 | other | BB10 package/store asset (core_textselection_fcc_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_tap_down.png | file | 738 | other | BB10 package/store asset (core_textselection_fcc_tap_down.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_tap_left.png | file | 2018 | other | BB10 package/store asset (core_textselection_fcc_tap_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_tap_right.png | file | 1988 | other | BB10 package/store asset (core_textselection_fcc_tap_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/core_textselection_fcc_tap_up.png | file | 762 | other | BB10 package/store asset (core_textselection_fcc_tap_up.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/ic_drag.png | file | 109 | other | BB10 package/store asset (ic_drag.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/ic_left.png | file | 1907 | other | BB10 package/store asset (ic_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_8/ic_right.png | file | 1883 | other | BB10 package/store asset (ic_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_enabled.png | file | 1491 | other | BB10 package/store asset (core_textselection_enabled.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_base.png | file | 14731 | other | BB10 package/store asset (core_textselection_fcc_base.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_drag_handle.png | file | 829 | other | BB10 package/store asset (core_textselection_fcc_drag_handle.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_drag_handle_pressed.png | file | 852 | other | BB10 package/store asset (core_textselection_fcc_drag_handle_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_pressed.png | file | 20224 | other | BB10 package/store asset (core_textselection_fcc_pressed.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_tap_down.png | file | 829 | other | BB10 package/store asset (core_textselection_fcc_tap_down.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_tap_left.png | file | 2179 | other | BB10 package/store asset (core_textselection_fcc_tap_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_tap_right.png | file | 2145 | other | BB10 package/store asset (core_textselection_fcc_tap_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/core_textselection_fcc_tap_up.png | file | 824 | other | BB10 package/store asset (core_textselection_fcc_tap_up.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/ic_drag.png | file | 109 | other | BB10 package/store asset (ic_drag.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/ic_left.png | file | 2030 | other | BB10 package/store asset (ic_left.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/bucket_9/ic_right.png | file | 1989 | other | BB10 package/store asset (ic_right.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/default_audio_track.png | file | 466624 | other | BB10 package/store asset (default_audio_track.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/splash-landscape.jpg | file | 153343 | other | BB10 package/store asset (splash-landscape.jpg) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/splash-portrait.jpg | file | 146910 | other | BB10 package/store asset (splash-portrait.jpg) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/virtualkeys-landscape.png | file | 2414 | other | BB10 package/store asset (virtualkeys-landscape.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/virtualkeys-portrait.png | file | 1015 | other | BB10 package/store asset (virtualkeys-portrait.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/virtualkeys.320x80.png | file | 1015 | other | BB10 package/store asset (virtualkeys.320x80.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/images/virtualkeys.80x320.png | file | 2414 | other | BB10 package/store asset (virtualkeys.80x320.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK |  |
| native/init.cfg | file | 27835 | other | 4.3 init service graph (710 lines) | init reads it; servicemanager/zygote/media/installd/keystore; SurfaceFlinger started by system_server | NO A11 init.cfg. Correct design keeps stock init/4.3 core; A11 must not replace it | KEEP-CONTRACT |  |
| native/sbin/adbd | file | 78796 | elf | 4.3 adbd | adbd socket/debug | not needed by A11; QNX sshd/adbd | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/sbin/android_launcher | file | 18056 | elf | QNX player namespace launcher | uid/gid 800, /data,/system symlinks, env, forks wrapper, exec /system/bin/init | NO A11 equivalent. Keep stock; A11 runs behind the shell card/on-demand; do not replace | KEEP-DONOT | needed: libslog2.so.1,libz.so,libc.so.3,libm.so.2,libcpp-ne.so.4 |
| native/scripts/android-player-cmd.sh | file | 704 | other | Factory player lifecycle script (android-player-cmd.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/ap-startup-peak-mem-usage.sh | file | 1795 | other | Factory player lifecycle script (ap-startup-peak-mem-usage.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/capture-logs.py | file | 71103 | other | Factory player lifecycle script (capture-logs.py) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/clean-android-core.sh | file | 620 | other | Factory player lifecycle script (clean-android-core.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/kill-android-apps.sh | file | 176 | other | Factory player lifecycle script (kill-android-apps.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/kill-android-core.sh | file | 313 | other | Factory player lifecycle script (kill-android-core.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/launch-android.sh | file | 149 | other | Factory player lifecycle script (launch-android.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/launch-app.sh | file | 251 | other | Factory player lifecycle script (launch-app.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/logs_minimal.txt | file | 231 | other | Factory player lifecycle script (logs_minimal.txt) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/ls-oom-adj.sh | file | 534 | other | Factory player lifecycle script (ls-oom-adj.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/ps-android-apps.sh | file | 158 | other | Factory player lifecycle script (ps-android-apps.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/ps-android-core.sh | file | 305 | other | Factory player lifecycle script (ps-android-core.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/reboot-android.sh | file | 293 | other | Factory player lifecycle script (reboot-android.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/restart-android-core-wrapper.sh | file | 360 | other | Factory player lifecycle script (restart-android-core-wrapper.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/restart-android-core.sh | file | 2404 | other | Factory player lifecycle script (restart-android-core.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/restore-callback.sh | file | 609 | other | Factory player lifecycle script (restore-callback.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/restore-cleanup.sh | file | 591 | other | Factory player lifecycle script (restore-cleanup.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/scripts/start-android-core.sh | file | 1198 | other | Factory player lifecycle script (start-android-core.sh) | PPS launcher/control; QNX daemons; root chain | A11 integration must use relay/on-demand and keep this stock; do not replace the init chain | KEEP-CONTRACT |  |
| native/scripts/stop-android.sh | file | 171 | other | Factory player lifecycle script (stop-android.sh) | diagnostics/cleanup/ps | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/splash-landscape.png | hardlink | 0 | other | BB10 package/store asset (splash-landscape.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK | ; hardlink->sys.android.gYABgKAOw1czN6neiAT72SGO.ns/public/native/splash-landscape.png |
| native/splash-portrait.png | hardlink | 0 | other | BB10 package/store asset (splash-portrait.png) | navigator/appassets/installer | stock shell card uses stock icon/splash; A11 BAR would need its own; not runtime | KEEP-FALLBACK | ; hardlink->sys.android.gYABgKAOw1czN6neiAT72SGO.ns/public/native/splash-portrait.png |
| native/system/app/ApplicationsProvider.apk | file | 17253 | apk | 4.3 system app (com.android.providers.applications) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.providers.applications |
| native/system/app/ApplicationsProvider.odex | file | 24664 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/BackupRestoreConfirmation.apk | file | 104525 | apk | 4.3 system app (com.android.backupconfirm) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.backupconfirm |
| native/system/app/BackupRestoreConfirmation.odex | file | 9536 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/BasicDreams.apk | file | 23910 | apk | 4.3 system app (com.android.dreams.basic) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.dreams.basic |
| native/system/app/BasicDreams.odex | file | 16368 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/BlackBerryIME.apk | file | 237504 | apk | 4.3 system app (com.rim.inputmethod) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.inputmethod |
| native/system/app/BlackBerryIME.odex | file | 47776 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Bluetooth.apk | file | 568537 | apk | 4.3 system app (com.android.bluetooth) | Android/QNX player | not needed by A11; QNX Bluetooth | KEEP-FALLBACK | ; package=com.android.bluetooth |
| native/system/app/Bluetooth.odex | file | 652688 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Browser.apk | file | 1908111 | apk | 4.3 system app (com.android.browser) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.android.browser |
| native/system/app/Browser.odex | file | 930048 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Calculator.apk | file | 157614 | apk | 4.3 system app (com.android.calculator2) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.calculator2 |
| native/system/app/Calculator.odex | file | 362128 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/CalendarProvider.apk | file | 68250 | apk | 4.3 system app (com.android.providers.calendar) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.android.providers.calendar |
| native/system/app/CalendarProvider.odex | file | 388768 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/CertInstaller.apk | file | 116765 | apk | 4.3 system app (com.android.certinstaller) | Android/QNX player | A11 CertInstaller (app) | REPLACE-A11 | ; package=com.android.certinstaller |
| native/system/app/CertInstaller.odex | file | 41920 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Contacts.apk | file | 1530214 | apk | 4.3 system app (com.android.contacts) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.contacts |
| native/system/app/Contacts.odex | file | 1432696 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/ContactsProvider.apk | file | 87749 | apk | 4.3 system app (com.android.providers.contacts) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.android.providers.contacts |
| native/system/app/ContactsProvider.odex | file | 724112 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/DefaultContainerService.apk | file | 8825 | apk | 4.3 system app (com.android.defcontainer) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.defcontainer |
| native/system/app/DefaultContainerService.odex | file | 20432 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Development.apk | file | 60103 | apk | 4.3 system app (com.android.development) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.development |
| native/system/app/Development.odex | file | 147648 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/DownloadProvider.apk | file | 174105 | apk | 4.3 system app (com.android.providers.downloads) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.android.providers.downloads |
| native/system/app/DownloadProvider.odex | file | 319904 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/DownloadProviderUi.apk | file | 156841 | apk | 4.3 system app (com.android.providers.downloads.ui) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.providers.downloads.ui |
| native/system/app/DownloadProviderUi.odex | file | 40528 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/DrmProvider.apk | file | 24473 | apk | 4.3 system app (com.android.providers.drm) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.providers.drm |
| native/system/app/DrmProvider.odex | file | 12912 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/FusedLocation.apk | file | 3849 | apk | 4.3 system app (com.android.location.fused) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.location.fused |
| native/system/app/FusedLocation.odex | file | 12440 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Galaxy4.apk | file | 251957 | apk | 4.3 system app (com.android.galaxy4) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.galaxy4 |
| native/system/app/Galaxy4.odex | file | 21544 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Gallery2.apk | file | 3160571 | apk | 4.3 system app (com.android.gallery3d) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.android.gallery3d |
| native/system/app/Gallery2.odex | file | 2463240 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/GSF.apk | file | 6242 | apk | 4.3 system app (com.google.android.gsf) | Android/QNX player | not needed by A11; stock fallback | KEEP-FALLBACK | ; package=com.google.android.gsf |
| native/system/app/GSF.odex | file | 4392 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/HoloSpiralWallpaper.apk | file | 40079 | apk | 4.3 system app (com.android.wallpaper.holospiral) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.wallpaper.holospiral |
| native/system/app/HoloSpiralWallpaper.odex | file | 22792 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/HTMLViewer.apk | file | 8497 | apk | 4.3 system app (com.android.htmlviewer) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.htmlviewer |
| native/system/app/HTMLViewer.odex | file | 6928 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/InAppBilling.apk | file | 6498 | apk | 4.3 system app (com.android.vending.billing) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.vending.billing |
| native/system/app/InAppBilling.odex | file | 24944 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/InputDevices.apk | file | 49390 | apk | 4.3 system app (com.android.inputdevices) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.inputdevices |
| native/system/app/InputDevices.odex | file | 1488 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/KeyChain.apk | file | 47928 | apk | 4.3 system app (com.android.keychain) | Android/QNX player | A11 KeyChain (app) | REPLACE-A11 | ; package=com.android.keychain |
| native/system/app/KeyChain.odex | file | 29512 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/LiveWallpapers.apk | file | 1137595 | apk | 4.3 system app (com.android.wallpaper) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.wallpaper |
| native/system/app/LiveWallpapers.odex | file | 81816 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/LiveWallpapersPicker.apk | file | 161718 | apk | 4.3 system app (com.android.wallpaper.livepicker) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.wallpaper.livepicker |
| native/system/app/LiveWallpapersPicker.odex | file | 24320 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/MagicSmokeWallpapers.apk | file | 210350 | apk | 4.3 system app (com.android.magicsmoke) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.magicsmoke |
| native/system/app/MagicSmokeWallpapers.odex | file | 31208 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/MarketIntent.apk | file | 34229 | apk | 4.3 system app (com.rim.marketintent) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.marketintent |
| native/system/app/MarketIntent.odex | file | 4080 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/MusicFX.apk | file | 57906 | apk | 4.3 system app (com.android.musicfx) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.musicfx |
| native/system/app/MusicFX.odex | file | 86664 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeBBM.apk | file | 173433 | apk | 4.3 system app (com.rim.bbm) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.bbm |
| native/system/app/NativeBBM.odex | file | 2368 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeBrowser.apk | file | 177980 | apk | 4.3 system app (com.rim.browser) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.browser |
| native/system/app/NativeBrowser.odex | file | 2704 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeCalendar.apk | file | 190562 | apk | 4.3 system app (com.rim.calendar) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.calendar |
| native/system/app/NativeCalendar.odex | file | 6144 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeCamera.apk | file | 169165 | apk | 4.3 system app (com.rim.camera) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.camera |
| native/system/app/NativeCamera.odex | file | 15280 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeCellular.apk | file | 1516570 | apk | 4.3 system app (com.rim.cellular) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.cellular |
| native/system/app/NativeCellular.odex | file | 47976 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeContactPicker.apk | file | 173271 | apk | 4.3 system app (com.rim.contactpicker) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.contactpicker |
| native/system/app/NativeContactPicker.odex | file | 3536 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeEmail.apk | file | 176015 | apk | 4.3 system app (com.rim.email) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.email |
| native/system/app/NativeEmail.odex | file | 10944 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeFileViewer.apk | file | 204741 | apk | 4.3 system app (com.rim.fileviewer) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.fileviewer |
| native/system/app/NativeFileViewer.odex | file | 14576 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativePhone.apk | file | 175786 | apk | 4.3 system app (com.rim.phone) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.phone |
| native/system/app/NativePhone.odex | file | 4280 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeSmsMms.apk | file | 172053 | apk | 4.3 system app (com.rim.messaging) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.messaging |
| native/system/app/NativeSmsMms.odex | file | 9224 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NativeSpeech.apk | file | 43814 | apk | 4.3 system app (com.rim.speech) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.rim.speech |
| native/system/app/NativeSpeech.odex | file | 6472 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/NoiseField.apk | file | 65025 | apk | 4.3 system app (com.android.noisefield) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.noisefield |
| native/system/app/NoiseField.odex | file | 23304 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/OneTimeInitializer.apk | file | 2819 | apk | 4.3 system app (com.android.onetimeinitializer) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.onetimeinitializer |
| native/system/app/OneTimeInitializer.odex | file | 6424 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/PackageInstaller.apk | file | 419031 | apk | 4.3 system app (com.android.packageinstaller) | Android/QNX player | A11 PackageInstaller (priv-app, required) | REPLACE-A11 | ; package=com.android.packageinstaller |
| native/system/app/PackageInstaller.odex | file | 140600 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/PhaseBeam.apk | file | 61340 | apk | 4.3 system app (com.android.phasebeam) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.phasebeam |
| native/system/app/PhaseBeam.odex | file | 22840 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/PhotoTable.apk | file | 425413 | apk | 4.3 system app (com.android.dreams.phototable) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.dreams.phototable |
| native/system/app/PhotoTable.odex | file | 90864 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/PicoTts.apk | file | 10304 | apk | 4.3 system app (com.svox.pico) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.svox.pico |
| native/system/app/PicoTts.odex | file | 18312 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Provision.odex | file | 2160 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/QNXAppLauncher.apk | file | 1553738 | apk | 4.3 system app (com.qnx.android.app.launcher) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.qnx.android.app.launcher |
| native/system/app/QNXAppLauncher.odex | file | 17744 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/QNXInvokeProxy.apk | file | 7674 | apk | 4.3 system app (com.qnx.internal.qnxinvokeproxy) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.qnx.internal.qnxinvokeproxy |
| native/system/app/QNXInvokeProxy.odex | file | 5056 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/QNXLocationService.apk | file | 58127 | apk | 4.3 system app (com.qnx.android.location) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.qnx.android.location |
| native/system/app/QNXLocationService.odex | file | 16024 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/QNXMediaProvider.apk | file | 21545 | apk | 4.3 system app (com.qnx.providers.media) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.qnx.providers.media |
| native/system/app/QNXMediaProvider.odex | file | 288768 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/QuickSearchBox.apk | file | 261063 | apk | 4.3 system app (com.android.quicksearchbox) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.quicksearchbox |
| native/system/app/QuickSearchBox.odex | file | 504456 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Settings.apk | file | 7231485 | apk | 4.3 system app (com.android.settings) | Android/QNX player | A11 lean set has no Settings app; A11Home/SettingsProvider only (gap/optional) | REPLACE-A11 | ; package=com.android.settings |
| native/system/app/Settings.odex | file | 1341584 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/SettingsProvider.apk | file | 20887 | apk | 4.3 system app (com.android.providers.settings) | Android/QNX player | A11 SettingsProvider (priv-app, required) | REPLACE-A11 | ; package=com.android.providers.settings |
| native/system/app/SettingsProvider.odex | file | 80952 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/SharedStorageBackup.apk | file | 2766 | apk | 4.3 system app (com.android.sharedstoragebackup) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.sharedstoragebackup |
| native/system/app/SharedStorageBackup.odex | file | 9088 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/Shell.apk | file | 7406 | apk | 4.3 system app (com.android.shell) | Android/QNX player | A11 Shell (priv-app, required) | REPLACE-A11 | ; package=com.android.shell |
| native/system/app/Shell.odex | file | 18800 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/SoundRecorder.apk | file | 75576 | apk | 4.3 system app (com.android.soundrecorder) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.soundrecorder |
| native/system/app/SoundRecorder.odex | file | 25344 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/SystemUI.apk | file | 1559845 | apk | 4.3 system app (com.android.systemui) | Android/QNX player | A11 lean set has no SystemUI; stock shell/card is the UI; A11Home/Shell only | REPLACE-A11 | ; package=com.android.systemui |
| native/system/app/SystemUI.odex | file | 533776 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/TelephonyProvider.apk | file | 49259 | apk | 4.3 system app (com.android.providers.telephony) | Android/QNX player | not needed by A11; QNX telephony | KEEP-FALLBACK | ; package=com.android.providers.telephony |
| native/system/app/TelephonyProvider.odex | file | 103744 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/UserDictionaryProvider.apk | file | 3629 | apk | 4.3 system app (com.android.providers.userdictionary) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.providers.userdictionary |
| native/system/app/UserDictionaryProvider.odex | file | 15544 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/VideoEditor.apk | file | 4725684 | apk | 4.3 system app (com.android.videoeditor) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.videoeditor |
| native/system/app/VideoEditor.odex | file | 390904 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/VisualizationWallpapers.apk | file | 168557 | apk | 4.3 system app (com.android.musicvis) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.musicvis |
| native/system/app/VisualizationWallpapers.odex | file | 38128 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/VpnDialogs.apk | file | 45334 | apk | 4.3 system app (com.android.vpndialogs) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.vpndialogs |
| native/system/app/VpnDialogs.odex | file | 9344 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/app/WAPPushManager.apk | file | 2745 | apk | 4.3 system app (com.android.smspush) | Android/QNX player | A11 lean set does not include this app; stock fallback; drop at Gate 5 | KEEP-FALLBACK | ; package=com.android.smspush |
| native/system/app/WAPPushManager.odex | file | 9704 | odex | 4.3 app odex | Dalvik | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/bin/abcc | file | 9656 | elf | 4.3 Dalvik/compiler tool | Dalvik/BCC; no A11 ART role | not needed by A11 (ART); stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libdl.so,libbcinfo.so,libbcc.so,libutils.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/am | file | 191 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/android_resmgr | file | 39408 | elf | QNX Android resource manager | /dev/android/{data,system,eventfd,sd,extsd}, /pps; CPU/mem/net | no A11 file; stock QNX resmgr required | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libsocket.so.3,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/app_process | file | 13908 | elf | 4.3 zygote/app_process | binder, zygote socket, system_server launch | A11 a11artprobe (custom QNX-hosted ART); not a drop-in for stock init | REPLACE-A11 | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libbinder.so,libandroid_runtime.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/binder | file | 30440 | elf | QNX binder resource manager (protocol 7) | /dev/binder | A11 libbinder in syslib/servlibs uses stock /dev/binder; no A11 resmgr | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/bmgr | file | 199 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/bootanimation | file | 22388 | elf | 4.3 boot animation | QNX Screen/EGL card | A11 a11dispd player/display daemon; different contract | REPLACE-A11 | needed: libslog2.so.1,libcutils.so,liblog.so,libandroidfw.so,libutils.so,libbinder.so,libui.so,libskia.so,libEGL.so,libGLESv1_CM.so,libgui.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/bu | file | 156 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/bugreport | file | 5504 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/cat | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/chmod | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/chown | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/cmp | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/content | file | 207 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/dalvikvm | file | 9624 | elf | 4.3 Dalvik/compiler tool | Dalvik/BCC; no A11 ART role | not needed by A11 (ART); stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libdvm.so,libssl.so,libz.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/dexopt | file | 9684 | elf | 4.3 Dalvik/compiler tool | Dalvik/BCC; no A11 ART role | not needed by A11 (ART); stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libexpat.so.2,libssl.so,libdvm.so,libcrypto.so,libicuuc_android.so,libicui18n_android.so,libcutils.so,liblog.so,libz.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/drmserver | file | 79952 | elf | 4.3 DRM server | DRM HAL/binder | A11 no DRM equivalent; gap | KEEP-GAP | needed: libslog2.so.1,libmedia.so,libutils.so,liblog.so,libbinder.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/dumpstate | file | 38668 | elf | 4.3 dumpstate | debug/bugreport | not needed by A11 | KEEP-FALLBACK | needed: libslog2.so.1,libsocket.so.3,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/dumpsys | file | 9716 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libutils.so,liblog.so,libbinder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/epolld | file | 13808 | elf | QNX epoll bridge | /dev/android/epoll | no A11 file; stock QNX daemon | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/exe_shim | file | 43124 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libchost_log.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/getprop | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/gzip | file | 9660 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libz.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/ime | file | 194 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/init | file | 59204 | elf | 4.3 Android init (service graph from init.cfg) | reads native/init.cfg; starts servicemanager/zygote/media/... and sets properties | NO A11 equivalent. Correct design keeps stock init; do not replace it with a shell script | KEEP-CONTRACT | needed: libslog2.so.1,liblogwrap.so,libcutils.so,liblog.so,libselinux.so,libEGL.so,libbionic.so,libm_android.so,libsocket.so.3,libscreen.so.1,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/input | file | 201 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/installd | file | 30688 | elf | 4.3 installd | installd socket; APK/data install | A11Bridge/PM install path; no A11 installd binary; gap | KEEP-GAP | needed: libslog2.so.1,libsocket.so.3,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/keystore | file | 38736 | elf | 4.3 keystore | /data/misc/keystore; keystore binder | A11 no keystore service; QNX/keystore gap | KEEP-GAP | needed: libslog2.so.1,libsocket.so.3,libnbutil.so.1,libcutils.so,libcrypto.so,libhardware.so,libkeystore_binder.so,libutils.so,liblog.so,libbinder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/linker | file | 320088 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libm.so.2 |
| native/system/bin/linker_helper | file | 39020 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libchost_log.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/ln | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/log | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/logcat | file | 13888 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libnbutil.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/logd | file | 14456 | elf | QNX Android logger | /dev/log/{main,system,events,radio} | A11 libs/android logs use QNX logd; no A11 binary | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/logwrapper | file | 16400 | elf | 4.3 Android shell/tool | Android/QNX | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libsocket.so.3,libexpat.so.2,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/lowmemorykiller | file | 14128 | elf | QNX Android bootstrap daemon | /dev/android/lowmemorykiller; fork/kill policy | no A11 file; stock QNX daemon is required | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libc.so.3,libpps.so.1,libm.so.2,libcpp-ne.so.4 |
| native/system/bin/ls | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/media | file | 210 | other | 4.3 Android shell/tool | Android/QNX | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/bin/mediaserver | file | 13888 | elf | 4.3 media server | audio/camera/media HALs | A11 media/audio/camera path not shipped; QNX HAL gap | KEEP-GAP | needed: libslog2.so.1,libaudioflinger.so,libcameraservice.so,libmedialogservice.so,libcutils.so,libnbaio.so,libmedia.so,libmediaplayerservice.so,libutils.so,liblog.so,libbinder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/mkdir | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/mksh | file | 158188 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/monkey | file | 217 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/mv | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/pm | file | 191 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/printenv | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/ps | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/requestsync | file | 188 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/rild | file | 5536 | elf | 4.3 telephony/RIL | QNX radio/PPS | not needed by A11; QNX telephony | KEEP-FALLBACK | needed: libslog2.so.1,libsocket.so.3,liblog.so,libcutils.so,libril.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/rm | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/rmdir | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/screencap | file | 9712 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libutils.so,libbinder.so,libskia.so,libui.so,libgui.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/sensorservice | file | 5516 | elf | 4.3 Android shell/tool | Android/QNX | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libsensorservice.so,libbinder.so,libutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/service | file | 13852 | elf | 4.3 Android shell/tool | Android/QNX | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libutils.so,libbinder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/servicemanager | file | 9780 | elf | 4.3 binder service manager | /dev/binder service registry | A11 FakeServiceManager/a11artprobe; no standalone servicemanager | KEEP-FALLBACK | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/setprop | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/settings | file | 178 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/sh | file | 158188 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/shrimp | file | 71808 | elf | QNX player debug/companion service | /pps/services/android, /pps/system/navigator/control | optional stock; no A11 equivalent | KEEP-FALLBACK | needed: libslog2.so.1,libc.so.3,libpps.so.1,libPushService.so.1,libsqlite3.so.1,libz.so.2,libcpp-ne.so.4 |
| native/system/bin/sleep | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/start | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/stop | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/surfaceflinger | file | 9644 | elf | 4.3 SurfaceFlinger (started by system_server) | QNX Screen via libframebuffer_screen/libhwcwindow | A11 a11dispd software renderer; no HWC/gralloc; gap | KEEP-GAP | needed: libslog2.so.1,libsurfaceflinger.so,libbinder.so,libutils.so,libcutils.so,libframebuffer_screen.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/svc | file | 192 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/system_server | file | 5500 | elf | 4.3 system_server | framework services, SurfaceFlinger, apps | A11 framework/system_server hosted by a11artprobe; no A11 binary | REPLACE-A11 | needed: libslog2.so.1,libutils.so,libbinder.so,libsystem_server.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/toolbox | file | 22232 | elf | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libselinux.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/bin/uiautomator | file | 3748 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/wm | file | 190 | other | 4.3 shell/toolbox utility | QNX shell/syscall | not needed by A11; QNX shell | KEEP-FALLBACK |  |
| native/system/bin/r | file | 6004 | elf | 4.3 telephony/RIL | QNX radio/PPS | not needed by A11; QNX telephony | KEEP-FALLBACK | needed: libc.so.3 |
| native/system/build.cfg | file | 1038 | other | 4.3 build identity/properties | API 18/BOOTCLASSPATH | A11 uses A11Bridge/API 30 env; do not use 4.3 SDK 18 for A11 | KEEP-CONTRACT |  |
| native/system/etc/apns-conf.xml | file | 6575 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/audio_effects.conf | file | 4305 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/event-log-tags | file | 14791 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/fallback_fonts.xml | file | 5497 | other | 4.3 font config | Android font manager | A11 root/etc/fonts.xml; replace/partial | REPLACE-A11 |  |
| native/system/etc/hosts | file | 25 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/media_codecs.xml | file | 7440 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/media_profiles.xml | file | 6376 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/mkshrc | file | 1308 | other | 4.3 system config | Android media/network/telephony | A11/QNX config differs; not needed or partial | KEEP-FALLBACK |  |
| native/system/etc/NOTICE.html.gz | file | 90712 | other | 4.3 system config | Android/QNX | not needed/partial by A11 | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.bluetooth.xml | file | 820 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.bluetooth_le.xml | file | 830 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.camera.flash-autofocus.xml | file | 1052 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.camera.front.xml | file | 877 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.camera.xml | file | 877 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.location.gps.xml | file | 942 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.nfc.xml | file | 873 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.sensor.gyroscope.xml | file | 806 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.sensor.light.xml | file | 816 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.sensor.proximity.xml | file | 815 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.telephony.cdma.xml | file | 883 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.telephony.gsm.xml | file | 881 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.touchscreen.multitouch.jazzhand.xml | file | 1144 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.hardware.wifi.xml | file | 829 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/android.software.live_wallpaper.xml | file | 1050 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/com.android.location.provider.xml | file | 828 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/com.google.android.maps.xml | file | 797 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/handheld_core_hardware.xml | file | 3407 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/permissions/platform.xml | file | 5524 | other | 4.3 hardware/permission XML | Android permission database | A11 root/etc/permissions has its own set; 4.3 XML not used | KEEP-FALLBACK |  |
| native/system/etc/ppp/ip-up-vpn | file | 5412 | elf | 4.3 PPP config | Android VPN/network | not needed by A11; QNX networking | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/etc/security/cacerts/006016b6.0 | file | 1696 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/02265526.0 | file | 1610 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/039c618a.0 | file | 1606 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/062cdee6.0 | file | 1306 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/080911ac.0 | file | 2155 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/09789157.0 | file | 1501 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/0f11b315.0 | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/106f3e4d.0 | file | 1167 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/116bf586.0 | file | 1066 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/157753a5.0 | file | 1598 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/1e09d511.0 | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/1ec4d31a.0 | file | 1180 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/201cada0.0 | file | 2094 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/244b5494.0 | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/24ad0b63.0 | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/2b349938.0 | file | 1281 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/2c543cd1.0 | file | 1293 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/2e4eed3c.0 | file | 1570 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/3513523f.0 | file | 1415 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/3b2716e5.0 | file | 2183 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/40193066.0 | file | 2159 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/40547a79.0 | file | 1566 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/415660c1.0 | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/415660c1.1 | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/442adcac.0 | file | 1196 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/480720ec.0 | file | 1346 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/48bec511.0 | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/4a6481c9.0 | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/4bfab552.0 | file | 1476 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/4c35a837.0 | file | 1029 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/4f316efb.0 | file | 2122 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/5273a94c.0 | file | 2321 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/5443e9e3.0 | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/55a10908.0 | file | 1143 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/562ad774.0 | file | 1488 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/578d5c04.0 | file | 1220 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/57bcb2da.0 | file | 2126 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/592c0a9a.0 | file | 1606 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/5ad8a5d6.0 | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/5f267794.0 | file | 1817 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/63ea8c08.0 | file | 2045 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/653b494a.0 | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/6b99d060.0 | file | 1720 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/6cc3c4c3.0 | file | 1204 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/6cc3c4c3.1 | file | 1224 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/6e8ec1c2.0 | file | 2041 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/6faac4e3.0 | file | 1180 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/706f604c.0 | file | 1590 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/76cb8f92.0 | file | 1395 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/76faf6c0.0 | file | 2431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/79ad8b43.0 | file | 1009 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/7d0b38bd.0 | file | 1358 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/812e17de.0 | file | 1395 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/823a0832.0 | file | 2037 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/876f1e28.0 | file | 2004 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/8867006a.0 | file | 2016 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/930ac5d2.0 | file | 2126 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/93bc0acc.0 | file | 1281 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/97fecd7d.0 | file | 1366 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/98ec67f0.0 | file | 1253 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/98ec67f0.1 | file | 1232 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/9af9f759.0 | file | 1143 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/9c8dfbd4.0 | file | 830 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/a8dee976.0 | file | 2134 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ad088e1d.0 | file | 2012 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ae8153b9.0 | file | 2837 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ae8153b9.1 | file | 2748 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/aee5f10d.0 | file | 1582 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b1159c4c.0 | file | 1427 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b13cc6df.0 | file | 1683 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b204d74a.0 | file | 1809 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b66938e9.0 | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b727005e.0 | file | 1968 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/b7a5b843.0 | file | 1346 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ba89ed3b.0 | file | 1582 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/bad35b78.0 | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c01cdfa2.0 | file | 1777 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c089bbbd.0 | file | 1017 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c0ff1f52.0 | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c5e082db.0 | file | 1744 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c692a373.0 | file | 952 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/c99398f3.0 | file | 1310 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ca6e4ad9.0 | file | 2110 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cb357862.0 | file | 1184 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cbeee9e2.0 | file | 1318 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cbf06781.0 | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cd58d51e.0 | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_02FAF3E291435468607857694DF5E45B68851868.pem | file | 1598 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_039EEDB80BE7A03C6953893B20D2D9323A4C2AFD.pem | file | 1521 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_0483ED3399AC3608058722EDBC5E4600E3BEF9D7.pem | file | 1683 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_0563B8630D62D75ABBC8AB1E4BDFB5A899B24D43.pem | file | 1427 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_07E032E020B72C3F192F0628A2593A19A70F069E.pem | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_0B7199A1C7F3ADDF7BA7EAB8EB574AE80D60DDDE.pem | file | 2037 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_0B77BEBBCB7AA24705DECC0FBD6A02FC7ABD9B52.pem | file | 1180 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_132D0D45534B6997CDB2D5C339E25576609B5CC6.pem | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_1F4914F7D874951DDDAE02C0BEFD3A2D82755185.pem | file | 2431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_204285DCF7EB764195578E136BD4B7D1E98E46A5.pem | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_20D80640DF9B25F512253A11EAF7598AEB14B547.pem | file | 1167 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_216B2A29E62A00CE820146D8244141B92511B279.pem | file | 1379 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_22D5D8DF8F0231D18DF79DB7CF8A2D64C93F6C3A.pem | file | 1358 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_23E594945195F2414803B4D564D2A3A3F5D88B8C.pem | file | 1204 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_25019019CFFBD9991CB76825748D945F30939542.pem | file | 1310 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_2796BAE63F1801E277261BA0D77770028F20EEE4.pem | file | 1525 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_293621028B20ED02F566C532D1D6ED909F45002F.pem | file | 1281 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_317A2AD07F2B335EF5A1C34E4B57E8B7D8F1FCA6.pem | file | 1143 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_31F1FD68226320EEC63B3F9DEA4A3E537C7C3917.pem | file | 2004 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_323C118E1BF7B8B65254E2E2100DD6029037F096.pem | file | 1346 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_3679CA35668772304D30A5FB873B0FA77BB70D54.pem | file | 1777 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_36B12B49F9819ED74C9EBC380FC6568F5DACB2F7.pem | file | 1301 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_379A197B418545350CA60369F33C2EAF474F2079.pem | file | 2016 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_3921C115C15D0ECA5CCB5BC4F07D21D8050B566A.pem | file | 1399 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_3A44735AE581901F248661461E3B9CC45FF53A1B.pem | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_3E2BF7F2031B96F38CE6C4D8A85D3E2D58476A0F.pem | file | 2837 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_3E5D358F283A0F647C1C927FFBAAD4852D997256.pem | file | 2159 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_47BEABC922EAE80E78783462A79F45C254FDE68B.pem | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_4EB6D578499B1CCF5F581EAD56BE3D9B6744A5E5.pem | file | 1809 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_503006091D97D4F5AE39F7CBE7927D7D652D3431.pem | file | 1582 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_51C6E70849066EF392D45CA00D6DA3628FC35239.pem | file | 2321 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_55A6723ECBF2ECCDC3237470199D2ABE11E381D1.pem | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_56E0FAC03B8F18235518E5D311CAE8C24331AB66.pem | file | 2134 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_590D2D7D884F402E617EA562321765CF17D894E9.pem | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_5D003860F002ED829DEAA41868F788186D62127F.pem | file | 1696 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_5F3B8CF2F810B37D78B4CEEC1919C37334B9C774.pem | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_5F43E5B1BFF8788CAC1CC7CA4A9AC6222BCC34C6.pem | file | 1395 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_5FB7EE0633E259DBAD0C4C9AE6D38F1A61C7DC25.pem | file | 1444 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_61EF43D77FCAD46151BC98E0C35912AF9FEB6311.pem | file | 1557 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_6252DC40F71143A22FDE9EF7348E064251B18118.pem | file | 1196 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_627F8D7827656399D27D7F9044C9FEB3F33EFA9A.pem | file | 1232 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_6631BF9EF74F9EB6C9D5A60CBA6ABED1F7BDEF7B.pem | file | 1566 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_67650DF17E8E7E5B8240A4F4564BCFE23D69C6F0.pem | file | 2110 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_6782AAE0EDEEE21A5839D3C0CD14680A4F60142A.pem | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_69BD8CF49CD300FB592E1793CA556AF3ECAA35FB.pem | file | 1143 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_74207441729CDD92EC7931D823108DC28192E2BB.pem | file | 1375 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_742C3192E607E424EB4549542BE1BBC53E6174E2.pem | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_75E0ABB6138512271C04F85FDDDE38E4B7242EFE.pem | file | 1431 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_7E784A101C8265CC2DE1F16D47B440CAD90A1945.pem | file | 1025 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_85371CA6E550143DCE2803471BDE3A09E8F8770F.pem | file | 1180 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_85A408C09C193E5D51587DCDD61330FD8CDE37BF.pem | file | 1395 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_85B5FF679B0C79961FC86E4422004613DB179284.pem | file | 2094 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_8782C6C304353BCFD29692D2593E7D44D934FF11.pem | file | 1427 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_887A79406A2E614FB65FA6255E1411E4E13A760A.pem | file | 1366 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_8C96BAEBDD2B070748EE303266A0F3986E7CAE58.pem | file | 2183 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_8CF427FD790C3AD166068DE81E57EFBB932272D4.pem | file | 1610 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_8D08FC43C0770CA84F4DCCB2D41A5D956D786DC4.pem | file | 2041 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_8D1784D537F3037DEC70FE578B519A99E610D7B0.pem | file | 1066 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_91C6D6EE3E8AC86384E548C299295C756C817B81.pem | file | 1570 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_925A8F8D2C6D04E0665F596AFF22D863E8256F3F.pem | file | 1501 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_97817950D81C9670CC34D809CF794431367EF474.pem | file | 952 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_99A69BE61AFE886B4D2B82007CB854FC317E1539.pem | file | 1817 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_9BAAE59F56EE21CB435ABE2593DFA7F040D11DCB.pem | file | 2126 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_9C615C4D4D85103A5326C24DBAEAE4A2D2D5CC97.pem | file | 1488 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_9F744E9F2B4DBAEC0F312C50B6563B8E2D93C311.pem | file | 1017 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_9FAD91A6CE6AC6C50047C44EC9D4A50D92D84979.pem | file | 1224 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_A1DB6393916F17E4185509400415C70240B0AE6B.pem | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_A1E7C600AA4170E5B74BC94F9B9703EDC261B4B9.pem | file | 2045 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_A3F1333FE242BFCFC5D14E8F394298406810D1A0.pem | file | 2748 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_A8985D3A65E5E5C4B2D7D66D40C6DD2FB19C5436.pem | file | 1415 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_A9E9780814375888F20519B06D2B0D2B6016907D.pem | file | 1318 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_AADBBC22238FC401A127BB38DDF41DDB089EF012.pem | file | 1017 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_AD7E1C28B064EF8F6003402014C3D0E3370EB58A.pem | file | 1545 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_ADB35DAC2770C885222A892DC0D66274A82797FF.pem | file | 741 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B172B1A56D95F91FE50287E14D37EA6A4463768A.pem | file | 1744 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B1BC968BD4F49D622AA89A81F2150152A41D829C.pem | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B31EB1B740E36C8402DADC37D44DF5D4674952F9.pem | file | 1720 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B3EAC44776C9C81CEAF29D95B6CCA0081B67EC9D.pem | file | 1184 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B435D4E1119D1C6690A749EBB394BD637BA782B7.pem | file | 1606 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B51C067CEE2B0C3DF855AB2D92F4FE39D4E70F0E.pem | file | 1476 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B80186D1EB9C86A54104CF3054F34C52B7E558C6.pem | file | 1590 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_B8236B002F1D16865301556C11A437CAEBFFC3BB.pem | file | 830 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_C8EC8C879269CB4BAB39E98D7E5767F31495739D.pem | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_CA3AFBCF1240364B44B216208880483919937CF7.pem | file | 2118 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_CE6A64A309E42FBBD9851C453E6409EAE87D60F1.pem | file | 911 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_CF9E876DD3EBFC422697A3B5A37AA076A9062348.pem | file | 1346 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D1EB23A46D17D68FD92564C2F1F1601764D8E349.pem | file | 1594 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D23209AD23D314232174E40D7F9D62139786633A.pem | file | 1220 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D4DE20D05E66FC53FE1A50882C78DB2852CAE474.pem | file | 1338 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D69B561148F01C77C54578C10926DF5B856976AD.pem | file | 1306 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D8A6332CE0036FB185F6634F7D6A066526322827.pem | file | 1968 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_D8C5388AB7301B1B6ED47AE645253A6F9F1A2761.pem | file | 2122 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_DA40188B9189A3EDEEAEDA97FE2F9DF5B7D18A41.pem | file | 1009 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_DE28F4A4FFE5B92FA3C503D1A349A7F9962A8212.pem | file | 1293 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_DE3F40BD5093D39B6C60F6DABC076201008976C9.pem | file | 2155 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_E0AB059420725493056062023670F7CD2EFC6666.pem | file | 1253 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_E621F3354379059A4B68309D8A2F74221587EC79.pem | file | 2012 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_F17F6FB631DC99E3A3C87FFE1CF1811088D96033.pem | file | 1606 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_F18B538D1BE903B6A6F056435B171589CAF36BF2.pem | file | 1582 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_F373B387065A28848AF2F34ACE192BDDC78E9CAC.pem | file | 2126 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_F8F8D5BDF9F2F3852B1569D137C04BCB9A96F21A.pem | file | 1029 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/cert_F9B5B632455F9CBEEC575F80DCE96E2CC7B278B7.pem | file | 1281 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/d7e8dc79.0 | file | 2118 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/dc45b0bd.0 | file | 1557 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/e2799e36.0 | file | 1521 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/eacdeb40.0 | file | 1399 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ee1365c0.0 | file | 1561 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ee64a828.0 | file | 1594 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/eed8c118.0 | file | 1017 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/ef2f636c.0 | file | 1025 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/f060240e.0 | file | 1375 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/f081611a.0 | file | 1525 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/f3377b1b.0 | file | 1301 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/f387163d.0 | file | 1545 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/f39fc864.0 | file | 1427 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/fa373084.0 | file | 1379 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/cacerts/fc43ba30.0 | file | 741 | other | 4.3 system CA certificate | TLS/OTA trust | A11 root lacks etc/security/cacerts in the lean tree; TLS trust gap; copy CA store or use Conscrypt roots | KEEP-GAP |  |
| native/system/etc/security/mac_permissions.xml | file | 10787 | other | 4.3 Android security policy/OTA cert | SELinux/OTA | A11 has no SELinux (QNX authman); not needed for app launch; OTA trust may need certs | KEEP-FALLBACK |  |
| native/system/etc/security/otacerts.zip | file | 1311 | other | 4.3 Android security policy/OTA cert | SELinux/OTA | A11 has no SELinux (QNX authman); not needed for app launch; OTA trust may need certs | KEEP-FALLBACK |  |
| native/system/etc/system_fonts.xml | file | 3418 | other | 4.3 font config | Android font manager | A11 root/etc/fonts.xml; replace/partial | REPLACE-A11 |  |
| native/system/fonts/AndroidClock.ttf | file | 5116 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/AndroidClock_Highlight.ttf | file | 4824 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/AndroidClock_Solid.ttf | file | 4824 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/AndroidEmoji.ttf | file | 448680 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Clockopia.ttf | file | 6880 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidNaskh-Regular.ttf | file | 89456 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidNaskhUI-Regular.ttf | file | 111520 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSans-Bold.ttf | file | 117240 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSans.ttf | file | 114976 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansArmenian.ttf | file | 13856 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansDevanagari-Regular.ttf | file | 123372 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansEthiopic-Regular.ttf | file | 227928 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansFallback.ttf | file | 4529044 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansGeorgian.ttf | file | 21096 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansHebrew-Bold.ttf | file | 30280 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansHebrew-Regular.ttf | file | 30024 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansMono.ttf | file | 119380 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansTamil-Bold.ttf | file | 36448 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansTamil-Regular.ttf | file | 36308 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSansThai.ttf | file | 35480 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSerif-Bold.ttf | file | 249880 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSerif-BoldItalic.ttf | file | 265008 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSerif-Italic.ttf | file | 251944 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/DroidSerif-Regular.ttf | file | 248904 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/MTLmr3m.ttf | file | 2871020 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NanumGothic.ttf | file | 1429144 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansBengali-Bold.ttf | file | 104376 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansBengali-Regular.ttf | file | 107312 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansBengaliUI-Bold.ttf | file | 104948 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansBengaliUI-Regular.ttf | file | 107868 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansKannada-Bold.ttf | file | 77724 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansKannada-Regular.ttf | file | 78928 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansKannadaUI-Bold.ttf | file | 77784 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansKannadaUI-Regular.ttf | file | 78968 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansMalayalam-Bold.ttf | file | 55932 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansMalayalam-Regular.ttf | file | 55980 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansMalayalamUI-Bold.ttf | file | 55972 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansMalayalamUI-Regular.ttf | file | 56016 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansTelugu-Bold.ttf | file | 111424 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansTelugu-Regular.ttf | file | 112068 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansTeluguUI-Bold.ttf | file | 111512 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/NotoSansTeluguUI-Regular.ttf | file | 112128 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-Bold.ttf | file | 117240 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-BoldItalic.ttf | file | 120668 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-Italic.ttf | file | 101180 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-Light.ttf | file | 115200 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-LightItalic.ttf | file | 118728 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-Regular.ttf | file | 114976 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-Thin.ttf | file | 115632 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/Roboto-ThinItalic.ttf | file | 119376 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/RobotoCondensed-Bold.ttf | file | 115036 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/RobotoCondensed-BoldItalic.ttf | file | 118580 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/RobotoCondensed-Italic.ttf | file | 118064 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/fonts/RobotoCondensed-Regular.ttf | file | 114568 | other | 4.3 font | Android font manager | A11 root/fonts has its own 255 fonts; 4.3 font not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/framework/am.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/am.odex | file | 43880 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/android.policy.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 framework.jar (merged) | REPLACE-A11 |  |
| native/system/framework/android.policy.odex | file | 562984 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/android.test.runner.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/android.test.runner.odex | file | 187768 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/apache-xml.jar | file | 18027 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 apexroot apache-xml.jar | REPLACE-A11 |  |
| native/system/framework/apache-xml.odex | file | 1378680 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/bmgr.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/bmgr.odex | file | 14888 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/bouncycastle.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 apexroot bouncycastle.jar | REPLACE-A11 |  |
| native/system/framework/bouncycastle.odex | file | 1099216 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/bu.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/bu.odex | file | 5080 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/com.android.location.provider.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/com.android.location.provider.odex | file | 10888 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/content.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/content.odex | file | 17640 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/core-junit.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 android.test.*/apex core-junit | REPLACE-A11 |  |
| native/system/framework/core-junit.odex | file | 27576 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/core.jar | file | 3128 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 apexroot core-oj/core-libart | REPLACE-A11 |  |
| native/system/framework/core.odex | file | 3566248 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/ext.jar | file | 659797 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/ext.jar | REPLACE-A11 |  |
| native/system/framework/ext.odex | file | 1510336 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/framework-res.apk | file | 9753091 | apk | 4.3 framework jar/resource | QNX/Android framework | A11 root/framework/framework-res.apk | REPLACE-A11 | ; package=android |
| native/system/framework/framework.jar | file | 18482 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/framework.jar | REPLACE-A11 |  |
| native/system/framework/framework.odex | file | 11098392 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/ime.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/ime.odex | file | 6832 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/input.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/input.odex | file | 7248 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/javax.obex.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/javax.obex.odex | file | 58320 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/media_cmd.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/media_cmd.odex | file | 8616 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/mms-common.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/ims-common.jar (different package) | REPLACE-A11 |  |
| native/system/framework/mms-common.odex | file | 130440 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/monkey.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/monkey.odex | file | 120152 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/OSMgmaps.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | not needed by A11; Amazon maps stock | KEEP-FALLBACK |  |
| native/system/framework/OSMgmaps.odex | file | 280344 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/pm.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/pm.odex | file | 40120 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/requestsync.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/requestsync.odex | file | 8968 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/services.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/services.jar | REPLACE-A11 |  |
| native/system/framework/services.odex | file | 3463104 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/settings.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/settings.odex | file | 8152 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/svc.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/svc.odex | file | 10408 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/telephony-common.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/telephony-common.jar | REPLACE-A11 |  |
| native/system/framework/telephony-common.odex | file | 1278048 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/uiautomator.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/uiautomator.odex | file | 114616 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/voip-common.jar | file | 313 | jar | 4.3 framework jar/resource | QNX/Android framework | A11 top/voip-common.jar | REPLACE-A11 |  |
| native/system/framework/voip-common.odex | file | 171680 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/framework/wm.jar | file | 313 | jar | 4.3 framework/app command jar | Android framework | not needed by A11; A11 uses its own jars/Bridge | KEEP-FALLBACK |  |
| native/system/framework/wm.odex | file | 6656 | odex | 4.3 Dalvik odex | Dalvik/ART cache | 4.3 Dalvik odex; not needed by A11/ART; keep stock fallback; drop at Gate 5 | KEEP-FALLBACK |  |
| native/system/lib/drm/libfwdlockengine.so | file | 59668 | elf | 4.3 drm effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libutils.so,liblog.so,libdl.so,libcrypto.so,libssl.so,libdrmframework.so,libicui18n_android.so,libicuuc_android.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/egl/egl.cfg | file | 20 | other | 4.3 EGL config/library | QNX Screen/EGL | A11 a11dispd/EGL/GLES path; partial | KEEP-GAP |  |
| native/system/lib/egl/libGLES_android.so | file | 104016 | elf | 4.3 EGL config/library | QNX Screen/EGL | A11 a11dispd/EGL/GLES path; partial | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libhardware.so,libutils.so,liblog.so,libpixelflinger.so,libETC1.so,libui.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/audio.primary.default.so | file | 13944 | elf | 4.3 HAL module | libasound.so.2, libaudio_manager.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libaudioutils.so,libdl.so,libbionic.so,libm_android.so,libasound.so.2,libaudio_manager.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/audio_policy.default.so | file | 9716 | elf | 4.3 HAL module | libaudio_manager.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libbionic.so,libm_android.so,libaudio_manager.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/bluetooth.default.so | file | 164616 | elf | 4.3 HAL module | libbtapi.so.1, libforensics.so.1, libpps.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libsocket.so.3,libbtapi.so.1,libaudio_manager.so.1,libforensics.so.1,libpps.so.1,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/camera.default.so | file | 275448 | elf | 4.3 HAL module | libcamapi.so.1, libcsm.so.1, libpps.so.1, libhwplatform.so | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libcutils.so,libcamera_client.so,libbinder.so,libhardware.so,libjpeg_android.so,libmedia.so,libui.so,libhwplatform.so,libbionic.so,libm_android.so,libcamapi.so.1,libexif.so.1,libpps.so.1,libcsm.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/gps.default.so | file | 14096 | elf | 4.3 HAL module | liblocation_manager.so.1, libpps.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libbionic.so,libm_android.so,libpps.so.1,libm.so.2,libsocket.so.3,liblocation_manager.so.1,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/gralloc.Adreno.so | file | 14184 | elf | 4.3 HAL module | libscreen.so.1, libgralloc_screen.so, libframebuffer_screen.so, libhwplatform.so, libimg.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libGLESv1_CM.so,libhardware.so,libframebuffer_screen.so,libgralloc_screen.so,libhwplatform.so,libbionic.so,libm_android.so,libscreen.so.1,libimg.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/gralloc.default.so | file | 9996 | elf | 4.3 HAL module | libscreen.so.1, libgralloc_screen.so, libframebuffer_screen.so, libhwplatform.so, libimg.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libhardware.so,libframebuffer_screen.so,libhwplatform.so,libbionic.so,libm_android.so,libscreen.so.1,libimg.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/gralloc.SGX.so | file | 14176 | elf | 4.3 HAL module | libscreen.so.1, libgralloc_screen.so, libframebuffer_screen.so, libhwplatform.so, libimg.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libhardware.so,libframebuffer_screen.so,libgralloc_screen.so,libhwplatform.so,libbionic.so,libm_android.so,libscreen.so.1,libimg.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/hwcomposer.default.so | file | 5536 | elf | 4.3 HAL module | libhwcwindow.so, libframebuffer_screen.so, libEGL.so | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libEGL.so,libhardware.so,libhwcwindow.so,libframebuffer_screen.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/keystore.default.so | file | 9760 | elf | 4.3 HAL module | libkeystore_binder.so, libcrypto.so | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,libcrypto.so,liblog.so,libkeystore_binder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/local_time.default.so | file | 5524 | elf | 4.3 HAL module | none (pure) | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/power.default.so | file | 5504 | elf | 4.3 HAL module | none (pure) | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/hw/sensors.default.so | file | 10732 | elf | 4.3 HAL module | libpps.so.1 | A11 has no equivalent HAL for this device path; stubs only/gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libui.so,libbionic.so,libm_android.so,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroid.so | file | 67556 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,liblog.so,libcutils.so,libandroidfw.so,libutils.so,libbinder.so,libui.so,libgui.so,libandroid_runtime.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroidfw.so | file | 237716 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libbinder.so,libskia.so,libz.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroidloader.so | file | 38936 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libchost_log.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroid_ndk.so | file | 67556 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,liblog.so,libcutils.so,libandroidfw.so,libutils.so,libbinder.so,libui.so,libgui.so,libandroid_runtime.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroid_runtime.so | file | 790264 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,libexpat.so.2,libandroidfw.so,libnativehelper.so,liblog.so,libcutils.so,libutils.so,libbinder.so,libui.so,libgui.so,libcamera_client.so,libskia.so,libsqlite.so,libdvm.so,libEGL.so,libGLESv1_CM.so,libGLESv2.so,libETC1.so,libhardware.so,libhardware_legacy.so,libselinux.so,libsonivox.so,libcrypto.so,libssl.so,libicuuc_android.so,libicui18n_android.so,libmedia.so,libjpeg_android.so,libharfbuzz_ng.so,libz.so,libhwui.so,libsmartdl.so,libdl.so,libbionic.so,libm_android.so,libsocket.so.3,libpps.so.1,libcontext.so.1,libnfc.so.1,libtrackpad_converter.so.1,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libandroid_servers.so | file | 118240 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,libandroid_runtime.so,libandroidfw.so,libcutils.so,liblog.so,libhardware.so,libhardware_legacy.so,libnativehelper.so,libsystem_server.so,libutils.so,libui.so,libinput.so,libskia.so,libgui.so,libsuspend.so,libbionic.so,libcrypto.so,libframebuffer_screen.so,libm_android.so,libclipboard.so.1,libscreen.so.1,libbb_a11y_rt.so.1,libbb_a11y_at.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libaudioeffect_jni.so | file | 22304 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libandroid_runtime.so,libnativehelper.so,libmedia.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libaudioflinger.so | file | 377960 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libaudioutils.so,libcommon_time_client.so,libcutils.so,libutils.so,liblog.so,libbinder.so,libmedia.so,libnbaio.so,libhardware.so,libhardware_legacy.so,libeffects.so,libdl.so,libpowermanager.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libaudioutils.so | file | 9584 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libspeexresampler.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libbcc.sha1.so | file | 5364 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libbcc.so | file | 681280 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbcinfo.so,libLLVM.so,libdl.so,libutils.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libbcinfo.so | file | 175152 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libLLVM.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libbinder.so | file | 196008 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libbionic.so | file | 85244 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,libc.so.3,libnbutil.so.1,libmmrndclient.so.1,libsocket.so.3,libstrm.so.1,libpps.so.1,libforensics.so.1,libm.so.2,libcpp-ne.so.4 |
| native/system/lib/libbluetooth_jni.so | file | 60428 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libnativehelper.so,libcutils.so,libutils.so,liblog.so,libhardware.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcameraservice.so | file | 497636 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,libui.so,liblog.so,libutils.so,libbinder.so,libcutils.so,libmedia.so,libcamera_client.so,libgui.so,libhardware.so,libsync.so,libcamera_metadata.so,libjpeg_android.so,libbionic.so,libm_android.so,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcamera_client.so | file | 211884 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libbinder.so,libhardware.so,libui.so,libgui.so,libcamera_metadata.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcamera_metadata.so | file | 23528 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libchost.so | file | 86152 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libsocket.so.3,libchost_log.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libchost_log.so | file | 5400 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libchromium_net.so | file | 2037376 | elf | 4.3 browser engine library | Android WebKit/Chromium | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libsocket.so.3,libexpat.so.2,libcrypto.so,libssl.so,libz.so,libicuuc_android.so,libicui18n_android.so,libsqlite.so,libcutils.so,liblog.so,libdl.so,libutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libclcore.bc | file | 167100 | other | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK |  |
| native/system/lib/libclcore_debug.bc | file | 162736 | other | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK |  |
| native/system/lib/libclcore_neon.bc | file | 157976 | other | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK |  |
| native/system/lib/libcommon_time_client.so | file | 71496 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libbinder.so,libhardware.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcompiler_rt.so | file | 26016 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm_android.so,libcpp-ne.so.4,libc.so.3,libm.so.2 |
| native/system/lib/libcorkscrew.so | file | 5368 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcrypto.so | file | 928916 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libdl.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libctest.so | file | 5432 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libcutils.so | file | 51528 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libnbutil.so.1,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdefcontainer_jni.so | file | 5488 | elf | 4.3 default-container/package-installer JNI | Android PM/installd | A11 PackageInstaller/PM path; no 4.3 JNI; gap | KEEP-GAP | needed: libslog2.so.1,libnativehelper.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdl.so | file | 5316 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdrm1.so | file | 34416 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libutils.so,libcutils.so,liblog.so,libcrypto.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdrm1_jni.so | file | 13836 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libdrm1.so,libnativehelper.so,libutils.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdrmframework.so | file | 109008 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libutils.so,liblog.so,libbinder.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdrmframework_jni.so | file | 34888 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libdrmframework.so,liblog.so,libutils.so,libandroid_runtime.so,libnativehelper.so,libbinder.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libdvm.so | file | 941764 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libframebuffer_screen.so,libcorkscrew.so,libcutils.so,libdl.so,liblog.so,libnativehelper.so,libselinux.so,libz.so,libsmartdl.so,libbionic.so,libm_android.so,libsocket.so.3,libnbutil.so.1,libtracelog.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libeffects.so | file | 9624 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libEGL.so | file | 339800 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libGLES_trace.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libemoji.so | file | 9660 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libETC1.so | file | 9484 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libexif_android.so | file | 39020 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libexif_jni.so | file | 9664 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libnativehelper.so,libcutils.so,libutils.so,liblog.so,libexif_android.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libFFTEm.so | file | 208768 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libnativehelper.so,libutils.so,liblog.so,libskia.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libfilterfw.so | file | 150996 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,libGLESv2.so,libEGL.so,libgui.so,libdl.so,libcutils.so,libutils.so,liblog.so,libandroid.so,libjnigraphics.so,libmedia.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libfilterpack_imageproc.so | file | 9492 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libfilterfw.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libframebuffer_screen.so | file | 17928 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libhardware.so,libbionic.so,libm_android.so,libscreen.so.1,libimg.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libGLESv1_CM.so | file | 29928 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libEGL.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libGLESv2.so | file | 38092 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libEGL.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libGLESv3.so | file | 38092 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libEGL.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libGLES_trace.so | file | 358412 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libgralloc_screen.so | file | 13724 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libhardware.so,libbionic.so,libm_android.so,libscreen.so.1,libimg.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libgui.so | file | 253960 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libbinder.so,libcutils.so,libEGL.so,libGLESv2.so,libsync.so,libui.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libhardware.so | file | 5468 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libhardware_legacy.so | file | 5472 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libharfbuzz.so | file | 169688 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libfreetype.so.1,libcutils.so,libicuuc_android.so,libicui18n_android.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libharfbuzz_ng.so | file | 322132 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libicuuc_android.so,libicui18n_android.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libhwcwindow.so | file | 13840 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libbionic.so,libm_android.so,libscreen.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libhwplatform.so | file | 9524 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libhwui.so | file | 212660 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libGLESv2.so,libskia.so,libui.so,libRS.so,libRScpp.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libicui18n_android.so | file | 1242876 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libicuuc_android.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libicuuc_android.so | file | 1034148 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libinput.so | file | 283356 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libandroidfw.so,libutils.so,libhardware.so,libhardware_legacy.so,libskia.so,libgui.so,libui.so,libframebuffer_screen.so,libhwcwindow.so,libbionic.so,libm_android.so,libscreen.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjavacore.so | file | 296544 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,libexpat.so.2,liblog.so,libnativehelper.so,libicuuc_android.so,libicui18n_android.so,libssl.so,libcrypto.so,libz.so,libbionic.so,libm_android.so,libsocket.so.3,libnbutil.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjnigraphics.so | file | 5432 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libskia.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjni_BlackBerryIME.so | file | 22160 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,liblog.so,libui.so,libinput.so,libcutils.so,libutils.so,libbionic.so,libm_android.so,libinput_client.so.1,libinput_utilities.so.1,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjni_eglfence.so | file | 5392 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,liblog.so,libEGL.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjni_filtershow_filters.so | file | 58752 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,liblog.so,libjnigraphics.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjni_mosaic.so | file | 212100 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,liblog.so,libGLESv2.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libjpeg_android.so | file | 210668 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libkeystore_binder.so | file | 38476 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libsocket.so.3,libbinder.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libLLVM.so | file | 9310920 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/liblog.so | file | 17916 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/liblogwrap.so | file | 12104 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libmedia.so | file | 649180 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libexpat.so.2,libui.so,liblog.so,libcutils.so,libutils.so,libbinder.so,libsonivox.so,libicuuc_android.so,libcamera_client.so,libstagefright_foundation.so,libgui.so,libdl.so,libaudioutils.so,libbionic.so,libm_android.so,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libmedialogservice.so | file | 22032 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libmedia.so,libbinder.so,libutils.so,liblog.so,libnbaio.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libmediaplayerservice.so | file | 585116 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libcamera_client.so,libcutils.so,liblog.so,libdl.so,libgui.so,libmedia.so,libsonivox.so,libstagefright.so,libstagefright_foundation.so,libstagefright_omx.so,libstagefright_wfd.so,libutils.so,libvorbisidec.so,libui.so,libhwplatform.so,libbionic.so,libm_android.so,libmmrndclient.so.1,libstrm.so.1,libpps.so.1,libsocket.so.3,libaudio_manager.so.1,libcsm.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libmedia_jni.so | file | 194496 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libnativehelper.so,libutils.so,libbinder.so,libmedia.so,libskia.so,libui.so,liblog.so,libcutils.so,libgui.so,libstagefright.so,libstagefright_foundation.so,libcamera_client.so,libexif_android.so,libstagefright_amrnb_common.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libm_android.so | file | 108340 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libnativehelper.so | file | 9528 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libnbutil.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libnbaio.so | file | 30428 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libcommon_time_client.so,libcutils.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libnetutils.so | file | 22156 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libnfc_ndef.so | file | 5376 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libOpenMAXAL.so | file | 9532 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libwilhelm.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libOpenSLES.so | file | 9532 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libwilhelm.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libpixelflinger.so | file | 130288 | elf | 4.3 graphics/IME JNI library | QNX Screen/EGL/IME | A11 androidlibs/stubs; no 4.3 JNI; gap/fallback | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libpower.so | file | 5452 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libpowermanager.so | file | 13752 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libutils.so,libbinder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libpthread.so | file | 5316 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libqnxlocationservice.so | file | 18280 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libcutils.so,libnativehelper.so,libandroid_runtime.so,libbionic.so,libm_android.so,libpps.so.1,libsocket.so.3,liblocation_manager.so.1,libgeo_search.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libril.so | file | 35924 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libbinder.so,libcutils.so,libhardware_legacy.so,libbionic.so,libm_android.so,libpthread.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libRS.so | file | 225512 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libfreetype.so.1,liblog.so,libcutils.so,libutils.so,libEGL.so,libGLESv1_CM.so,libGLESv2.so,libbcc.so,libui.so,libbcinfo.so,libLLVM.so,libgui.so,libsync.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libsocket.so.3,libcpp-ne.so.4,libc.so.3,libm.so.2 |
| native/system/lib/libRScpp.so | file | 51040 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libRS.so,libz.so,libcutils.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libRSCpuRef.so | file | 84840 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libRS.so,libcutils.so,libutils.so,liblog.so,libsync.so,libbcc.so,libbcinfo.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libcpp-ne.so.4,libc.so.3,libm.so.2 |
| native/system/lib/libRSDriver.so | file | 154128 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libRS.so,libRSCpuRef.so,liblog.so,libcutils.so,libutils.so,libEGL.so,libGLESv1_CM.so,libGLESv2.so,libbcc.so,libbcinfo.so,libLLVM.so,libui.so,libgui.so,libsync.so,libbionic.so,libm_android.so,libpthread.so,libdl.so,libcpp-ne.so.4,libc.so.3,libm.so.2 |
| native/system/lib/librs_jni.so | file | 31808 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libandroidfw.so,libnativehelper.so,libRS.so,libcutils.so,liblog.so,libskia.so,libutils.so,libui.so,libgui.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/librtp_jni.so | file | 113728 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libnativehelper.so,libcutils.so,libutils.so,liblog.so,libmedia.so,libstagefright_amrnb_common.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libselinux.so | file | 9412 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsensorservice.so | file | 96716 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libhardware.so,libhardware_legacy.so,libutils.so,liblog.so,libbinder.so,libui.so,libgui.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libskia.so | file | 2188732 | elf | 4.3 graphics/UI library | QNX Screen/EGL/GLES, libhwcwindow | A11 androidlibs/stubs + a11dispd software; HWC/gralloc gap | KEEP-GAP | needed: libslog2.so.1,libexpat.so.2,libfreetype.so.1,liblog.so,libcutils.so,libemoji.so,libjpeg_android.so,libutils.so,libz.so,libEGL.so,libGLESv2.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsmartdl.so | file | 9764 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libdl.so,libandroidloader.so,libchost_log.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsocket_android.so | file | 5376 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsonivox.so | file | 326384 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libutils.so,libcutils.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsoundpool.so | file | 13892 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libcutils.so,libutils.so,libandroid_runtime.so,libnativehelper.so,libmedia.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libspeech_jni.so | file | 17900 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libnativehelper.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libVoiceServices.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libspeexresampler.so | file | 19212 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsqlite.so | file | 345484 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libdl.so,liblog.so,libicuuc_android.so,libicui18n_android.so,libutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsqlite_jni.so | file | 30212 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libsqlite.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libSR_AudioIn.so | file | 5384 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libssl.so | file | 240008 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libcrypto.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright.so | file | 1127208 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libexpat.so.2,libbinder.so,libcamera_client.so,libcrypto.so,libcutils.so,libdl.so,libdrmframework.so,libgui.so,liblog.so,libmedia.so,libsonivox.so,libssl.so,libstagefright_omx.so,libstagefright_yuv.so,libsync.so,libui.so,libutils.so,libvorbisidec.so,libz.so,libicui18n_android.so,libicuuc_android.so,libhwplatform.so,libstagefright_enc_common.so,libstagefright_avc_common.so,libstagefright_foundation.so,libbionic.so,libm_android.so,libscreen.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefrighthw.so | file | 38940 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libutils.so,libcutils.so,libdl.so,libui.so,libhardware.so,libhwplatform.so,libbionic.so,libm_android.so,libresarb.so.1,libscreen.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_amrnb_common.so | file | 50720 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_avc_common.so | file | 21876 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_chromium_http.so | file | 68076 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libchromium_net.so,libutils.so,libcutils.so,liblog.so,libstagefright_foundation.so,libstagefright.so,libdrmframework.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_enc_common.so | file | 5340 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_foundation.so | file | 55388 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_omx.so | file | 109068 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libmedia.so,libutils.so,liblog.so,libui.so,libgui.so,libcutils.so,libstagefright_foundation.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_aacdec.so | file | 233124 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_aacenc.so | file | 286216 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_amrdec.so | file | 96772 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libstagefright_amrnb_common.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_amrnbenc.so | file | 63636 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libstagefright_amrnb_common.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_amrwbenc.so | file | 131532 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libstagefright_enc_common.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_flacenc.so | file | 175552 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_g711dec.so | file | 17948 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_gsmdec.so | file | 30480 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_h264dec.so | file | 125272 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_h264enc.so | file | 100588 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_avc_common.so,libstagefright_enc_common.so,libstagefright_foundation.so,libstagefright_omx.so,libutils.so,liblog.so,libui.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_mp3dec.so | file | 67480 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_mpeg4dec.so | file | 100572 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_mpeg4enc.so | file | 129296 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_enc_common.so,libstagefright_foundation.so,libstagefright_omx.so,libutils.so,liblog.so,libui.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_rawdec.so | file | 17904 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_vorbisdec.so | file | 22124 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libvorbisidec.so,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_vpxdec.so | file | 92352 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_soft_vpxenc.so | file | 249048 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libstagefright.so,libstagefright_omx.so,libstagefright_foundation.so,libutils.so,liblog.so,libhardware.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_wfd.so | file | 189508 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libbinder.so,libcutils.so,liblog.so,libgui.so,libmedia.so,libstagefright.so,libstagefright_foundation.so,libui.so,libutils.so,libbionic.so,libm_android.so,libsocket.so.3,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstagefright_yuv.so | file | 13664 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libstdc++_android.so | file | 9568 | elf | 4.3 Dalvik/BCC/LLVM library | Dalvik interpreter/JIT | not needed by A11 ART; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libbionic.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsurfaceflinger.so | file | 246272 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libhardware.so,libutils.so,libEGL.so,libGLESv1_CM.so,libbinder.so,libui.so,libgui.so,libhwcwindow.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsurfaceflinger_ddmconnection.so | file | 5404 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 a11dispd/software render/input or missing HAL; gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsuspend.so | file | 9608 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libcutils.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsync.so | file | 5372 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsystem_server.so | file | 9712 | elf | 4.3 Android NDK/runtime/support library | QNX bionic/ldqnx; pthread/socket | A11 androidlibs/libs/shim counterparts (modern ABI); not 1:1 | REPLACE-A11 | needed: libslog2.so.1,libandroid_runtime.so,libsensorservice.so,libsurfaceflinger.so,libinput.so,libutils.so,libbinder.so,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libsysutils.so | file | 18128 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libsocket.so.3,libnbutil.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libttscompat.so | file | 13896 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libandroid_runtime.so,libnativehelper.so,libmedia.so,libutils.so,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libttspico.so | file | 205116 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libexpat.so.2,libcutils.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libui.so | file | 51180 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 QNX OS dependency; not shipped by A11 | KEEP-DONOT | needed: libslog2.so.1,libcutils.so,libhardware.so,libsync.so,libutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libutils.so | file | 172340 | elf | QNX/RIM Android bridge library | QNX libc/libbinder/libscreen/PPS; daemons depend on this ABI | A11 shim/syslib/androidlibs counterpart; keep 4.3 copy for stock daemons | KEEP-DONOT | needed: libslog2.so.1,liblog.so,libcutils.so,libdl.so,libcorkscrew.so,libz.so,libpthread.so,libbionic.so,libm_android.so,libbacktrace.so.1,libsensor.so.1,libpps.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvariablespeed.so | file | 42896 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,libOpenSLES.so,libutils.so,libcutils.so,liblog.so,libandroid.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvideoeditorplayer.so | file | 130116 | elf | 4.3 video editor library | Android media | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libaudioflinger.so,libaudioutils.so,libbinder.so,libcutils.so,liblog.so,libEGL.so,libGLESv2.so,libgui.so,libmedia.so,libdrmframework.so,libstagefright.so,libstagefright_foundation.so,libstagefright_omx.so,libsync.so,libui.so,libutils.so,libvideoeditor_osal.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvideoeditor_core.so | file | 237316 | elf | 4.3 video editor library | Android media | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libaudioflinger.so,libaudioutils.so,libbinder.so,libcutils.so,liblog.so,libmedia.so,libstagefright.so,libstagefright_foundation.so,libstagefright_omx.so,libutils.so,libvideoeditor_osal.so,libvideoeditor_videofilters.so,libvideoeditorplayer.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvideoeditor_jni.so | file | 89308 | elf | 4.3 video editor library | Android media | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libandroid_runtime.so,libaudioflinger.so,libaudioutils.so,libbinder.so,libcutils.so,liblog.so,libdl.so,libgui.so,libmedia.so,libnativehelper.so,libstagefright.so,libstagefright_foundation.so,libstagefright_omx.so,libutils.so,libvideoeditor_core.so,libvideoeditor_osal.so,libvideoeditor_videofilters.so,libvideoeditorplayer.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvideoeditor_osal.so | file | 22140 | elf | 4.3 video editor library | Android media | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvideoeditor_videofilters.so | file | 13588 | elf | 4.3 video editor library | Android media | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libcutils.so,libutils.so,libvideoeditor_osal.so,libdl.so,libbionic.so,libm_android.so,libpthread.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libvorbisidec.so | file | 105212 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libwebcore.so | file | 7458080 | elf | 4.3 browser engine library | Android WebKit/Chromium | not needed by A11; stock fallback | KEEP-FALLBACK | needed: libslog2.so.1,libexpat.so.2,libxml2.so.1,libxslt.so.2,libEGL.so,libGLESv2.so,libandroid.so,libandroidfw.so,libandroid_runtime.so,libchromium_net.so,libcrypto.so,libcutils.so,libdl.so,libgui.so,libicuuc_android.so,libicui18n_android.so,liblog.so,libmedia.so,libnativehelper.so,libskia.so,libsqlite.so,libssl.so,libutils.so,libui.so,libz.so,libharfbuzz.so,libbionic.so,libm_android.so,libpthread.so,libsocket.so.3,libnbutil.so.1,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libwebrtc_audio_preprocessing.so | file | 447008 | elf | 4.3 JNI/media/telephony/BT/NFC/TTS library | QNX audio/BT/NFC/telephony/PPS; 4.3 JNI ABI | A11 not shipped; QNX HAL/app path gap | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libwilhelm.so | file | 166072 | elf | 4.3 media/audio/camera library | QNX audio/camera/PPS HALs | A11 media/audio/camera not shipped/partial; gap | KEEP-GAP | needed: libslog2.so.1,liblog.so,libutils.so,libmedia.so,libbinder.so,libstagefright.so,libstagefright_foundation.so,libcutils.so,libgui.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/libz.so | file | 83536 | elf | 4.3 crypto/data library | BoringSSL/SQLite/ICU | A11 libs/Conscrypt/sqlite/androidlibs; replace for A11 | REPLACE-A11 | needed: libslog2.so.1,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/soundfx/libaudiopreprocessing.so | file | 13780 | elf | 4.3 soundfx effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libwebrtc_audio_preprocessing.so,libspeexresampler.so,libutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/soundfx/libbundlewrapper.so | file | 63628 | elf | 4.3 soundfx effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/soundfx/libdownmix.so | file | 9624 | elf | 4.3 soundfx effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/soundfx/libreverbwrapper.so | file | 30076 | elf | 4.3 soundfx effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libcutils.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/soundfx/libvisualizer.so | file | 9576 | elf | 4.3 soundfx effect/DRM library | QNX/Android binder/media | A11 not shipped; gap/optional | KEEP-GAP | needed: libslog2.so.1,libcutils.so,liblog.so,libdl.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/lib/ssl/engines/libkeystore.so | file | 9740 | elf | 4.3 OpenSSL keystore engine | keystore binder/crypto | A11 Conscrypt/keystore path; not needed as 4.3 engine | KEEP-FALLBACK | needed: libslog2.so.1,libcrypto.so,liblog.so,libcutils.so,libutils.so,libbinder.so,libkeystore_binder.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/media/audio/alarms/Alarm_Beep_01.ogg | file | 16130 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Alarm_Beep_02.ogg | file | 5898 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Alarm_Beep_03.ogg | file | 21153 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Alarm_Buzzer.ogg | file | 11368 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Alarm_Classic.ogg | file | 27052 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Alarm_Rooster_02.ogg | file | 11160 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Argon.ogg | file | 117225 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Barium.ogg | file | 51499 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Carbon.ogg | file | 97611 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Cesium.ogg | file | 27025 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Fermium.ogg | file | 117227 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Hassium.ogg | file | 147068 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Helium.ogg | file | 147067 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Krypton.ogg | file | 103196 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Neon.ogg | file | 176788 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Neptunium.ogg | file | 97614 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Nobelium.ogg | file | 176792 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Osmium.ogg | file | 42488 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Oxygen.ogg | file | 27025 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Platinum.ogg | file | 112676 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Plutonium.ogg | file | 103252 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Promethium.ogg | file | 112676 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/alarms/Scandium.ogg | file | 47812 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Adara.ogg | file | 10414 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Aldebaran.ogg | file | 7593 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Altair.ogg | file | 7021 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Alya.ogg | file | 8927 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Antares.ogg | file | 10375 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Antimony.ogg | file | 27849 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/arcturus.ogg | file | 7908 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Arcturus.ogg | file | 7933 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Argon.ogg | file | 15851 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Beat_Box_Android.ogg | file | 34601 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Bellatrix.ogg | file | 15714 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Beryllium.ogg | file | 19381 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Betelgeuse.ogg | file | 16108 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/CaffeineSnake.ogg | file | 19121 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Canopus.ogg | file | 11948 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Capella.ogg | file | 13126 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Castor.ogg | file | 14648 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/CetiAlpha.ogg | file | 26158 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Cobalt.ogg | file | 18121 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Cricket.ogg | file | 10936 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/DearDeer.ogg | file | 18659 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Deneb.ogg | file | 14416 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Doink.ogg | file | 8911 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/DontPanic.ogg | file | 16985 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Drip.ogg | file | 13244 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Electra.ogg | file | 15199 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/F1_MissedCall.ogg | file | 11950 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/F1_New_MMS.ogg | file | 20983 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/F1_New_SMS.ogg | file | 11941 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Fluorine.ogg | file | 18674 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Fomalhaut.ogg | file | 22003 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Gallium.ogg | file | 12214 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Heaven.ogg | file | 38517 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Helium.ogg | file | 7445 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Highwire.ogg | file | 18442 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Hojus.ogg | file | 13986 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Iridium.ogg | file | 58227 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Krypton.ogg | file | 11566 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/KzurbSonar.ogg | file | 15619 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Lalande.ogg | file | 18138 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Merope.ogg | file | 18854 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Mira.ogg | file | 17711 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/moonbeam.ogg | file | 16243 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/OnTheHunt.ogg | file | 20052 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Palladium.ogg | file | 14645 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/pixiedust.ogg | file | 16905 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/pizzicato.ogg | file | 18884 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Plastic_Pipe.ogg | file | 6652 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Polaris.ogg | file | 20531 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Pollux.ogg | file | 23463 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Procyon.ogg | file | 22344 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Proxima.ogg | file | 13244 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Radon.ogg | file | 25356 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/regulus.ogg | file | 27852 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Rubidium.ogg | file | 21191 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Selenium.ogg | file | 10893 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Shaula.ogg | file | 24298 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/sirius.ogg | file | 26612 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Sirrah.ogg | file | 20976 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/SpaceSeed.ogg | file | 26180 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Spica.ogg | file | 9069 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Strontium.ogg | file | 39203 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Syrma.ogg | file | 8479 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/TaDa.ogg | file | 43522 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Talitha.ogg | file | 10435 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Tejat.ogg | file | 15866 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Thallium.ogg | file | 18235 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Tinkerbell.ogg | file | 18858 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/tweeters.ogg | file | 10421 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Upsilon.ogg | file | 24040 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/vega.ogg | file | 29476 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Vega.ogg | file | 29310 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Voila.ogg | file | 16487 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Xenon.ogg | file | 27860 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/notifications/Zirconium.ogg | file | 12697 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Andromeda.ogg | file | 24973 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/ANDROMEDA.ogg | file | 25014 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Aquila.ogg | file | 21457 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/ArgoNavis.ogg | file | 225891 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Atria.ogg | file | 89684 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Backroad.ogg | file | 36049 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/BeatPlucker.ogg | file | 28433 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/BentleyDubs.ogg | file | 30759 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Big_Easy.ogg | file | 46673 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/BirdLoop.ogg | file | 41828 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Bollywood.ogg | file | 39174 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/BOOTES.ogg | file | 26310 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/BussaMove.ogg | file | 48968 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Cairo.ogg | file | 37672 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Calypso_Steel.ogg | file | 38875 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CanisMajor.ogg | file | 31133 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CANISMAJOR.ogg | file | 31170 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CaribbeanIce.ogg | file | 30615 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Carina.ogg | file | 15384 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CASSIOPEIA.ogg | file | 31941 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Centaurus.ogg | file | 27644 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Champagne_Edition.ogg | file | 39921 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Club_Cubano.ogg | file | 37179 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CrayonRock.ogg | file | 37952 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CrazyDream.ogg | file | 206809 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/CurveBall.ogg | file | 30925 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Cygnus.ogg | file | 29807 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/DancinFool.ogg | file | 61434 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Ding.ogg | file | 15476 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/DonMessWivIt.ogg | file | 50545 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Draco.ogg | file | 31778 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/DreamTheme.ogg | file | 175423 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Eastern_Sky.ogg | file | 50578 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Enter_the_Nexus.ogg | file | 61699 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Eridani.ogg | file | 36585 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/EtherShake.ogg | file | 31563 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/FreeFlight.ogg | file | 113055 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/FriendlyGhost.ogg | file | 46425 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Funk_Yall.ogg | file | 39738 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/GameOverGuitar.ogg | file | 49978 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Gimme_Mo_Town.ogg | file | 38688 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Girtab.ogg | file | 44376 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Glacial_Groove.ogg | file | 54923 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Growl.ogg | file | 41094 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/HalfwayHome.ogg | file | 68588 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/hydra.ogg | file | 22962 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Hydra.ogg | file | 22924 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/InsertCoin.ogg | file | 15146 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Kuma.ogg | file | 164867 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/LoopyLounge.ogg | file | 38307 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/LoveFlute.ogg | file | 34627 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Lyra.ogg | file | 42540 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Machina.ogg | file | 38054 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/MidEvilJaunt.ogg | file | 28124 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/MildlyAlarming.ogg | file | 34864 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Nairobi.ogg | file | 41355 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Nassau.ogg | file | 44104 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/NewPlayer.ogg | file | 15563 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Noises1.ogg | file | 36287 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Noises2.ogg | file | 39025 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Noises3.ogg | file | 26662 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/No_Limits.ogg | file | 32933 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/OrganDub.ogg | file | 32640 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Orion.ogg | file | 54419 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Paradise_Island.ogg | file | 39199 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Pegasus.ogg | file | 86694 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Perseus.ogg | file | 236343 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/PERSEUS.ogg | file | 112981 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Playa.ogg | file | 56616 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Pyxis.ogg | file | 16639 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Rasalas.ogg | file | 178685 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Revelation.ogg | file | 52536 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Rigel.ogg | file | 57764 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Ring_Classic_02.ogg | file | 59024 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Ring_Digital_02.ogg | file | 21007 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Ring_Synth_02.ogg | file | 52809 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Ring_Synth_04.ogg | file | 43965 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Road_Trip.ogg | file | 49108 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/RomancingTheTone.ogg | file | 31641 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Safari.ogg | file | 42220 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Savannah.ogg | file | 39138 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Scarabaeus.ogg | file | 108945 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Sceptrum.ogg | file | 316370 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Seville.ogg | file | 44422 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Shes_All_That.ogg | file | 39413 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/SilkyWay.ogg | file | 44186 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/SitarVsSitar.ogg | file | 28898 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Solarium.ogg | file | 89515 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/SpringyJalopy.ogg | file | 26144 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Steppin_Out.ogg | file | 37847 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Terminated.ogg | file | 36620 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Testudo.ogg | file | 72078 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Themos.ogg | file | 175478 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Third_Eye.ogg | file | 36539 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Thunderfoot.ogg | file | 46049 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/TwirlAway.ogg | file | 26298 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/UrsaMinor.ogg | file | 185005 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/URSAMINOR.ogg | file | 144112 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/VeryAlarmed.ogg | file | 28691 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Vespa.ogg | file | 18043 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/World.ogg | file | 31136 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ringtones/Zeta.ogg | file | 77919 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/camera_click.ogg | file | 5951 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/camera_focus.ogg | file | 9376 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/Dock.ogg | file | 6327 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/Effect_Tick.ogg | file | 4077 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/KeypressDelete.ogg | file | 5832 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/KeypressReturn.ogg | file | 6246 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/KeypressSpacebar.ogg | file | 5952 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/KeypressStandard.ogg | file | 5837 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/Lock.ogg | file | 4661 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/LowBattery.ogg | file | 12401 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/Undock.ogg | file | 8240 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/Unlock.ogg | file | 4666 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/VideoRecord.ogg | file | 6483 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/media/audio/ui/WirelessChargingStarted.ogg | file | 12025 | other | 4.3 media/audio resource | Android media audio | A11 has no bootanimation/ringtones; not needed by A11 | KEEP-FALLBACK |  |
| native/system/native/lib/libc.so | file | 294088 | elf | QNX OS bridge library (libc.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT | needed: libdl.so,libchost.so |
| native/system/native/lib/libdl.so | file | 9292 | elf | QNX OS bridge library (libdl.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT |  |
| native/system/native/lib/libm.so | file | 103660 | elf | QNX OS bridge library (libm.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT | needed: libc.so |
| native/system/native/lib/libstdc++.so | file | 5300 | elf | QNX OS bridge library (libstdc++.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT | needed: libc.so |
| native/system/native/lib/libstlport.so | file | 210324 | elf | QNX OS bridge library (libstlport.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT | needed: libc.so,libstdc++.so,libm.so |
| native/system/native/lib/libthread_db.so | file | 5300 | elf | QNX OS bridge library (libthread_db.so) | QNX libc/libdl/libm/libstdc++/libstlport/libthread_db | A11 must use the same OS libs; not shipped in A11 | KEEP-DONOT | needed: libdl.so,libc.so |
| native/system/tts/lang_pico/de-DE_gl0_sg.bin | file | 634996 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/de-DE_ta.bin | file | 440732 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/en-GB_kh0_sg.bin | file | 584436 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/en-GB_ta.bin | file | 412248 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/en-US_lh0_sg.bin | file | 777396 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/en-US_ta.bin | file | 650668 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/es-ES_ta.bin | file | 256744 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/es-ES_zl0_sg.bin | file | 605280 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/fr-FR_nk0_sg.bin | file | 833236 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/fr-FR_ta.bin | file | 381936 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/it-IT_cm0_sg.bin | file | 628268 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/tts/lang_pico/it-IT_ta.bin | file | 252044 | other | 4.3 TTS data | Android TTS | not needed by A11; stock fallback | KEEP-FALLBACK |  |
| native/system/usr/icu/icudt50l.dat | file | 11608560 | other | 4.3 ICU data | ICU/i18n | A11 root/i18n/etc/icu; replace/partial | REPLACE-A11 |  |
| native/system/usr/idc/qwerty.idc | file | 869 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/idc/qwerty2.idc | file | 870 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keychars/BlackBerry.kcm | file | 722 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keychars/Generic.kcm | file | 14696 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keychars/qwerty.kcm | file | 15840 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keychars/qwerty2.kcm | file | 15710 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keychars/Virtual.kcm | file | 14464 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/AVRCP.kl | file | 894 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/BlackBerry.kl | file | 769 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Generic.kl | file | 9096 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/qwerty.kl | file | 2577 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_0079_Product_0011.kl | file | 737 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_045e_Product_028e.kl | file | 1277 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c216.kl | file | 1027 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c219.kl | file | 943 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c21f.kl | file | 950 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c294.kl | file | 1325 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c299.kl | file | 1392 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_046d_Product_c532.kl | file | 2793 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_054c_Product_0268.kl | file | 1454 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_0583_Product_2060.kl | file | 788 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_05ac_Product_0239.kl | file | 2399 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_0a5c_Product_8502.kl | file | 879 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1038_Product_1412.kl | file | 850 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_12bd_Product_d015.kl | file | 805 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1689_Product_fd00.kl | file | 988 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1689_Product_fd01.kl | file | 942 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1689_Product_fe00.kl | file | 942 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1bad_Product_f016.kl | file | 935 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1bad_Product_f023.kl | file | 940 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1bad_Product_f027.kl | file | 935 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1bad_Product_f036.kl | file | 951 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_1d79_Product_0009.kl | file | 1017 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_22b8_Product_093d.kl | file | 1994 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/keylayout/Vendor_2378_Product_100a.kl | file | 955 | other | 4.3 input keymap | Android input/QNX Screen | A11 root has no usr/keylayout; a11dispd/QNX input handles touch; keyboard/remote gap | KEEP-GAP |  |
| native/system/usr/share/bmd/RFFspeed_501.bmd | file | 12862 | other | 4.3 usr data | Android/QNX | not needed/partial by A11 | KEEP-FALLBACK |  |
| native/system/usr/share/bmd/RFFstd_501.bmd | file | 19586 | other | 4.3 usr data | Android/QNX | not needed/partial by A11 | KEEP-FALLBACK |  |
| native/system/usr/share/zoneinfo/setup | file | 13564 | other | 4.3 timezone data | tzdata | A11 root/tzdata; replace/partial | REPLACE-A11 |  |
| native/system/usr/share/zoneinfo/tzdata | file | 560770 | other | 4.3 timezone data | tzdata | A11 root/tzdata; replace/partial | REPLACE-A11 |  |
| native/system/xbin/dexdump | file | 60036 | elf | 4.3 Dalvik dexdump | Dalvik | not needed by A11; A11 uses ART/Bridge | KEEP-FALLBACK | needed: libslog2.so.1,libz.so,liblog.so,libbionic.so,libm_android.so,libm.so.2,libcpp-ne.so.4,libc.so.3 |
| native/system/xbin/btool | file | 1932 | other | AutoRoot v4 btool script | pathtrust/__root/notify/addons | KEEP STOCK; A11 must not replace; root chain | ROOT-KEEP |  |
| native/system/build.prop | symlink | 0 | other | 4.3 build identity/properties | API 18/BOOTCLASSPATH | A11 uses A11Bridge/API 30 env; do not use 4.3 SDK 18 for A11 | KEEP-CONTRACT | ; symlink->/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/system/build.cfg |
| native/version.txt | file | 31 | other | BB10 package descriptor/config (version.txt) | launcher/appassets; perimeter/autolaunch | A11 BAR/namespace needs its own descriptor; stock player keeps this one | KEEP-CONTRACT |  |


---

# Appendix B - 4.3 player appdata inventory

| Path | Type | Bytes | Role | QNX/HW | A11 counterpart | Disposition | Notes |
|---|---|---|---|---|---|---|---|
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/wifidirect | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/wifidirect/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/media | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/media/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/pim | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/pim/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/bluetooth | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/bluetooth/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/mmsynclite | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/mmsynclite/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/sharewith/search | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../sharewith/search/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/.migrate_complete | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/misc/keystore/.metadata | file | 4 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/misc/zoneinfo/tzdata | file | 507569 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/misc/zoneinfo/version | file | 5 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/misc/wifi/softap.conf | file | 33 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.applications/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.applications |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.backupconfirm/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.backupconfirm |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.dreams.basic/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.dreams.basic |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.inputmethod/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.inputmethod |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.bluetooth/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.bluetooth |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.browser |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/webview.db | file | 40960 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/autofill.db | file | 16384 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/browser2.db | file | 4096 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/browser2.db-wal | file | 346112 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/webview.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/autofill.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/databases/browser2.db-shm | file | 32768 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.browser/shared_prefs/com.android.browser_preferences.xml | file | 182 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.calculator2/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.calculator2 |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.calendar/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.calendar |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.calendar/shared_prefs/CalendarUpgradeReceiver.xml | file | 112 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.calendar/databases/calendar.db | file | 122880 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.calendar/databases/calendar.db-journal | file | 25136 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.certinstaller/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.certinstaller |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.contacts/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.contacts |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.contacts |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/shared_prefs/ContactsUpgradeReceiver.xml | file | 161 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/shared_prefs/com.android.providers.contacts_preferences.xml | file | 111 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/databases/contacts2.db | file | 339968 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/databases/contacts2.db-journal | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/databases/profile.db | file | 339968 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.contacts/databases/profile.db-journal | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.defcontainer/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.defcontainer |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.development/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.development |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.downloads/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.downloads |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.downloads/databases/downloads.db | file | 24576 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.downloads/databases/downloads.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.downloads.ui/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.downloads.ui |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.drm/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.drm |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.location.fused/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.location.fused |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.galaxy4/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.galaxy4 |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.gallery3d/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.gallery3d |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.gallery3d/shared_prefs/com.android.gallery3d_preferences.xml | file | 116 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.google.android.gsf/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.google.android.gsf |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.wallpaper.holospiral/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.wallpaper.holospiral |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.htmlviewer/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.htmlviewer |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.vending.billing/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.vending.billing |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.inputdevices/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.inputdevices |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.keychain/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.keychain |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.wallpaper/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.wallpaper |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.wallpaper.livepicker/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.wallpaper.livepicker |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.magicsmoke/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.magicsmoke |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.marketintent/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.marketintent |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.musicfx/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.musicfx |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.bbm/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.bbm |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.browser/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.browser |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.calendar/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.calendar |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.camera/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.camera |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.cellular/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.cellular |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.contactpicker/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.contactpicker |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.email/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.email |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.fileviewer/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.fileviewer |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.phone/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.phone |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.messaging/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.messaging |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.rim.speech/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.rim.speech |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.noisefield/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.noisefield |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.onetimeinitializer/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.onetimeinitializer |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.onetimeinitializer/shared_prefs/oti.xml | file | 115 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.packageinstaller/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.packageinstaller |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.phasebeam/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.phasebeam |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.dreams.phototable/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.dreams.phototable |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.svox.pico/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.svox.pico |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.android.app.launcher/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.qnx.android.app.launcher |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.internal.qnxinvokeproxy/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.qnx.internal.qnxinvokeproxy |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.android.location/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.qnx.android.location |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.qnx.providers.media |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/shared_prefs/MediaUpgradeReceiver.xml | file | 114 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/shared_prefs/com.qnx.providers.media_preferences.xml | file | 123 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/external.db | file | 4096 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/external.db-wal | file | 210152 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/external.db-shm | file | 32768 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/internal.db | file | 212992 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/internal.db-wal | file | 436752 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.qnx.providers.media/databases/internal.db-shm | file | 32768 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.quicksearchbox/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.quicksearchbox |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.settings/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.settings |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.settings/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.settings |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.settings/databases/settings.db | file | 69632 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.settings/databases/settings.db-journal | file | 21032 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.sharedstoragebackup/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.sharedstoragebackup |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.shell/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.shell |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.soundrecorder/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.soundrecorder |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.systemui/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.systemui |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.systemui/databases/qnx_settings.db | file | 20480 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.systemui/databases/qnx_settings.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.systemui/shared_prefs/compat.xml | file | 135 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.telephony/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.telephony |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.telephony/databases/telephony.db | file | 16384 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.telephony/databases/telephony.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.providers.userdictionary/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.providers.userdictionary |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.videoeditor/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.videoeditor |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.musicvis/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.musicvis |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.vpndialogs/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.vpndialogs |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/data/com.android.smspush/lib | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/app-lib/com.android.smspush |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/property/persist.sys.country | file | 2 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/property/persist.sys.language | file | 2 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/property/persist.sys.profiler_ms | file | 1 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/property/persist.sys.timezone | file | 18 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/property/persist.sys.localevar | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx/shrimp.pid | file | 8 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx/shrimp.sqlite | file | 32768 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx/synctimestamp | file | 15 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/usagestats/usage-20180221 | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/packages.list | file | 3433 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/users/0/accounts.db | file | 65536 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/users/0/accounts.db-journal | file | 16928 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/users/0/package-restrictions.xml | file | 516 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/users/0.xml | file | 180 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/users/userlist.xml | file | 128 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/uiderrors.txt | file | 58 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/packages.xml | file | 69274 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/sync/status.bin | file | 4 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/sync/stats.bin | file | 4 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/sync/pending.bin | file | 0 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/sync/accounts.xml | file | 185 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/permissions.db | file | 28672 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/inputmethod/subtypes.xml | file | 70 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/locksettings.db | file | 4096 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/locksettings.db-wal | file | 57712 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/locksettings.db-shm | file | 32768 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx_invoke_map.db | file | 45056 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/qnx_invoke_map.db-journal | file | 12824 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/dropbox/system_app_wtf@1519236036756.txt | file | 2049 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/dropbox/SYSTEM_BOOT@1519236045369.txt | file | 174 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/dropbox/SYSTEM_BOOT@1519236802466.txt | file | 174 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/called_pre_boots.dat | file | 291 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/permissions.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/registered_services/android.accounts.AccountAuthenticator.xml | file | 122 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/map.db | file | 16384 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/map.db-journal | file | 8720 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/appops.xml | file | 531 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/system/batterystats.bin | file | 4328 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/bugreports | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/data/com.android.shell/files/bugreports |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/user/0 | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /data/data/ |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/data/apdata/.layout_version | file | 2 | 4.3 player appdata data file | Android data/PM/keystore/browser/media | A11 /data/a11 seed; PM writes its own data | DATA |  |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/pps | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> /pps/accounts/1000/appserv/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/db | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../db |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/shared | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../shared |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/app | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../../../apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |
| sys.android.gYABgKAOw1czN6neiAT72SGO.ns/config | symlink | 0 | 4.3 player appdata symlink | shared/appdata layout | A11 /data/a11 seed; not a runtime asset | DATA | -> ../../config/sys.android.gYABgKAOw1czN6neiAT72SGO.ns |


---

# Appendix C - AutoRoot/var payload inventory

| Path | Type | Bytes | Role | QNX/HW | A11 counterpart | Disposition | Notes |
|---|---|---|---|---|---|---|---|
| android/getroot.1519236751/assets/links | file | 85 | AutoRoot v4 getroot rcfs payload | btool/pathtrust/root; QNX image mount | KEEP STOCK; root chain; do not replace | ROOT-KEEP |  |
| android/getroot.1519236751/assets/perms | file | 107 | AutoRoot v4 getroot rcfs payload | btool/pathtrust/root; QNX image mount | KEEP STOCK; root chain; do not replace | ROOT-KEEP |  |
| android/getroot.1519236751/assets/data/fs1.rcfs | file | 2334720 | AutoRoot v4 getroot rcfs payload | btool/pathtrust/root; QNX image mount | KEEP STOCK; root chain; do not replace | ROOT-KEEP |  |
| android/getroot.1519236751/assets/data/fs2.rcfs | file | 20480 | AutoRoot v4 getroot rcfs payload | btool/pathtrust/root; QNX image mount | KEEP STOCK; root chain; do not replace | ROOT-KEEP |  |
| android/getroot.1519236751/META-INF/MANIFEST.MF | file | 1446 | AutoRoot v4 getroot rcfs payload | btool/pathtrust/root; QNX image mount | KEEP STOCK; root chain; do not replace | ROOT-KEEP |  |


---

# Appendix D - complete A11 player inventory

| Path | Kind | Bytes | Role | QNX/HW | 4.3 counterpart | Disposition | Notes |
|---|---|---|---|---|---|---|---|
| top/a11_boot.sh | script | 1006 | A11 integration script (a11_boot.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11_incoming.sh | script | 726 | A11 integration script (a11_incoming.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11_restore_43.sh | script | 765 | A11 integration script (a11_restore_43.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11artprobe | file | 134212 | A11 runtime host (ART zygote/system_server) | QNX ldqnx/libc, liba11compat, /dev/binder | 4.3 app_process/zygote/system_server; not a stock-init drop-in | A11-CORE |  |
| top/a11boot_start.sh | script | 1241 | A11 integration script (a11boot_start.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/a11dispd | file | 17496 | A11 display/input/player daemon | QNX Screen/input; shell card group; PPS control | 4.3 bootanimation/SurfaceFlinger/HWC/input; must join the shell group | A11-CORE | display/input gap |
| top/a11shell | file | 19082 | A11 alternative shell/navigator shim | QNX Screen/input; navigatorshell replacement | 4.3 navigatorshell; not used with stock shell; child overlay failed | A11-LEGACY | do not use for stock-shell path |
| top/android.hidl.base-V1.0-java.jar | jar | 11614 | A11 runtime jar/library (android.hidl.base-V1.0-java.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.hidl.manager-V1.0-java.jar | jar | 27146 | A11 runtime jar/library (android.hidl.manager-V1.0-java.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.net.ipsec.ike.jar | jar | 455181 | A11 runtime jar/library (android.net.ipsec.ike.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.base.jar | jar | 30938 | A11 runtime jar/library (android.test.base.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.mock.jar | jar | 188947 | A11 runtime jar/library (android.test.mock.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/android.test.runner.jar | jar | 95254 | A11 runtime jar/library (android.test.runner.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/conscrypt.jar | jar | 408922 | A11 runtime jar/library (conscrypt.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ethernet-service.jar | jar | 42186 | A11 runtime jar/library (ethernet-service.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ext.jar | jar | 2202098 | A11 runtime jar/library (ext.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/faketest.jar | jar | 56093 | A11 runtime jar/library (faketest.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-atb-backward-compatibility.jar | jar | 890 | A11 runtime jar/library (framework-atb-backward-compatibility.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-statsd.jar | jar | 68614 | A11 runtime jar/library (framework-statsd.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-tethering.jar | jar | 54066 | A11 runtime jar/library (framework-tethering.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework-wifi.jar | jar | 645930 | A11 runtime jar/library (framework-wifi.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/framework.jar | jar | 27436673 | A11 runtime jar/library (framework.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/ims-common.jar | jar | 242926 | A11 runtime jar/library (ims-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/libart.so | so | 7160168 | A11 runtime jar/library (libart.so) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/org.apache.http.legacy.jar | jar | 450246 | A11 runtime jar/library (org.apache.http.legacy.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/run_zygote.sh | script | 2983 | A11 integration script (run_zygote.sh) | A11 env/zygote/relay/staging | 4.3 restart/start/launch scripts; A11 parallel/on-demand | A11-INTEG |  |
| top/services.jar | jar | 17039056 | A11 runtime jar/library (services.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/telephony-common.jar | jar | 3262014 | A11 runtime jar/library (telephony-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/voip-common.jar | jar | 762630 | A11 runtime jar/library (voip-common.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/androidlibs/android.frameworks.bufferhub@1.0.so | so | 108576 | A11 Android framework/system library (android.frameworks.bufferhub@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.cas.native@1.0.so | so | 73288 | A11 Android framework/system library (android.hardware.cas.native@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.cas@1.0.so | so | 204392 | A11 Android framework/system library (android.hardware.cas@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.common-V1-ndk_platform.so | so | 8232 | A11 Android framework/system library (android.hardware.common-V1-ndk_platform.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore-utils.so | so | 8232 | A11 Android framework/system library (android.hardware.configstore-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore@1.0.so | so | 111992 | A11 Android framework/system library (android.hardware.configstore@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.configstore@1.1.so | so | 90920 | A11 Android framework/system library (android.hardware.configstore@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.0.so | so | 337856 | A11 Android framework/system library (android.hardware.drm@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.1.so | so | 222704 | A11 Android framework/system library (android.hardware.drm@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.2.so | so | 338408 | A11 Android framework/system library (android.hardware.drm@1.2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.drm@1.3.so | so | 123104 | A11 Android framework/system library (android.hardware.drm@1.3.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@2.0.so | so | 68872 | A11 Android framework/system library (android.hardware.graphics.allocator@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@3.0.so | so | 68872 | A11 Android framework/system library (android.hardware.graphics.allocator@3.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.allocator@4.0.so | so | 64560 | A11 Android framework/system library (android.hardware.graphics.allocator@4.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.bufferqueue@1.0.so | so | 188808 | A11 Android framework/system library (android.hardware.graphics.bufferqueue@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.bufferqueue@2.0.so | so | 167536 | A11 Android framework/system library (android.hardware.graphics.bufferqueue@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common-V1-ndk_platform.so | so | 16504 | A11 Android framework/system library (android.hardware.graphics.common-V1-ndk_platform.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.0.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.1.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.common@1.2.so | so | 4120 | A11 Android framework/system library (android.hardware.graphics.common@1.2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@2.0.so | so | 77424 | A11 Android framework/system library (android.hardware.graphics.mapper@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@2.1.so | so | 82104 | A11 Android framework/system library (android.hardware.graphics.mapper@2.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@3.0.so | so | 85984 | A11 Android framework/system library (android.hardware.graphics.mapper@3.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.graphics.mapper@4.0.so | so | 115712 | A11 Android framework/system library (android.hardware.graphics.mapper@4.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.bufferpool@2.0.so | so | 167032 | A11 Android framework/system library (android.hardware.media.bufferpool@2.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.c2@1.0.so | so | 459960 | A11 Android framework/system library (android.hardware.media.c2@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.c2@1.1.so | so | 151952 | A11 Android framework/system library (android.hardware.media.c2@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media.omx@1.0.so | so | 364560 | A11 Android framework/system library (android.hardware.media.omx@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.media@1.0.so | so | 4120 | A11 Android framework/system library (android.hardware.media@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hardware.memtrack@1.0.so | so | 64560 | A11 Android framework/system library (android.hardware.memtrack@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.allocator@1.0.so | so | 68872 | A11 Android framework/system library (android.hidl.allocator@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.memory.token@1.0.so | so | 64560 | A11 Android framework/system library (android.hidl.memory.token@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.memory@1.0.so | so | 108264 | A11 Android framework/system library (android.hidl.memory@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.safe_union@1.0.so | so | 4120 | A11 Android framework/system library (android.hidl.safe_union@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.token@1.0-utils.so | so | 12472 | A11 Android framework/system library (android.hidl.token@1.0-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.hidl.token@1.0.so | so | 72848 | A11 Android framework/system library (android.hidl.token@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/android.system.suspend@1.0.so | so | 95744 | A11 Android framework/system library (android.system.suspend@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/capture_state_listener-aidl-V1-cpp.so | so | 22488 | A11 Android framework/system library (capture_state_listener-aidl-V1-cpp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libEGL.so | so | 156080 | A11 Android framework/system library (libEGL.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libETC1.so | so | 12320 | A11 Android framework/system library (libETC1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv1_CM.so | so | 24600 | A11 Android framework/system library (libGLESv1_CM.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv2.so | so | 69656 | A11 Android framework/system library (libGLESv2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libGLESv3.so | so | 69656 | A11 Android framework/system library (libGLESv3.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libRScpp.so | so | 230232 | A11 Android framework/system library (libRScpp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libSurfaceFlingerProp.so | so | 87416 | A11 Android framework/system library (libSurfaceFlingerProp.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_runtime.so | so | 1307424 | A11 Android framework/system library (libandroid_runtime.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_runtime_lazy.so | so | 8224 | A11 Android framework/system library (libandroid_runtime_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroid_servers.so | so | 551256 | A11 Android framework/system library (libandroid_servers.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroidfw.so | so | 339240 | A11 Android framework/system library (libandroidfw.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libandroidicu.so | so | 155712 | A11 Android framework/system library (libandroidicu.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libappfuse.so | so | 41112 | A11 Android framework/system library (libappfuse.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudioclient.so | so | 508864 | A11 Android framework/system library (libaudioclient.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiofoundation.so | so | 59000 | A11 Android framework/system library (libaudiofoundation.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiomanager.so | so | 17480 | A11 Android framework/system library (libaudiomanager.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudiopolicy.so | so | 16536 | A11 Android framework/system library (libaudiopolicy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libaudioutils.so | so | 103104 | A11 Android framework/system library (libaudioutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbacktrace.so | so | 118552 | A11 Android framework/system library (libbacktrace.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbase.so | so | 176896 | A11 Android framework/system library (libbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbinder.so | so | 509184 | A11 Android framework/system library (libbinder.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbinder_ndk.so | so | 50544 | A11 Android framework/system library (libbinder_ndk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbpf.so | so | 30184 | A11 Android framework/system library (libbpf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbpf_android.so | so | 41360 | A11 Android framework/system library (libbpf_android.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbufferhub.so | so | 45576 | A11 Android framework/system library (libbufferhub.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libbufferhubqueue.so | so | 86992 | A11 Android framework/system library (libbufferhubqueue.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libc++.so | so | 513464 | A11 Android framework/system library (libc++.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcamera_client.so | so | 320536 | A11 Android framework/system library (libcamera_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcamera_metadata.so | so | 40840 | A11 Android framework/system library (libcamera_metadata.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcgrouprc.so | so | 12344 | A11 Android framework/system library (libcgrouprc.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2.so | so | 4120 | A11 Android framework/system library (libcodec2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_client.so | so | 108968 | A11 Android framework/system library (libcodec2_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_hidl_client@1.0.so | so | 82176 | A11 Android framework/system library (libcodec2_hidl_client@1.0.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_hidl_client@1.1.so | so | 4120 | A11 Android framework/system library (libcodec2_hidl_client@1.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcodec2_vndk.so | so | 456544 | A11 Android framework/system library (libcodec2_vndk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcrypto.so | so | 860560 | A11 Android framework/system library (libcrypto.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libcutils.so | so | 54360 | A11 Android framework/system library (libcutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdataloader.so | so | 49448 | A11 Android framework/system library (libdataloader.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdatasource.so | so | 51888 | A11 Android framework/system library (libdatasource.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdebuggerd_client.so | so | 33208 | A11 Android framework/system library (libdebuggerd_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdexfile_support.so | so | 8320 | A11 Android framework/system library (libdexfile_support.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libdng_sdk.so | so | 587208 | A11 Android framework/system library (libdng_sdk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libexpat.so | so | 100976 | A11 Android framework/system library (libexpat.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libfmq.so | so | 12336 | A11 Android framework/system library (libfmq.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libft2.so | so | 590336 | A11 Android framework/system library (libft2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgralloctypes.so | so | 53600 | A11 Android framework/system library (libgralloctypes.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgraphicsenv.so | so | 43272 | A11 Android framework/system library (libgraphicsenv.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libgui.so | so | 798632 | A11 Android framework/system library (libgui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhardware.so | so | 8224 | A11 Android framework/system library (libhardware.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhardware_legacy.so | so | 16440 | A11 Android framework/system library (libhardware_legacy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libharfbuzz_ng.so | so | 721688 | A11 Android framework/system library (libharfbuzz_ng.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libheif.so | so | 26488 | A11 Android framework/system library (libheif.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidl-gen-utils.so | so | 41360 | A11 Android framework/system library (libhidl-gen-utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlallocatorutils.so | so | 8224 | A11 Android framework/system library (libhidlallocatorutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlbase.so | so | 580016 | A11 Android framework/system library (libhidlbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhidlmemory.so | so | 16976 | A11 Android framework/system library (libhidlmemory.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhwui.so | so | 6413072 | A11 Android framework/system library (libhwui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libhwui_r.so | so | 6413072 | A11 Android framework/system library (libhwui_r.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libicui18n.so | so | 1864544 | A11 Android framework/system library (libicui18n.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libicuuc.so | so | 1352392 | A11 Android framework/system library (libicuuc.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libimg_utils.so | so | 60296 | A11 Android framework/system library (libimg_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libincfs.so | so | 98832 | A11 Android framework/system library (libincfs.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libinput.so | so | 177208 | A11 Android framework/system library (libinput.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libion.so | so | 8224 | A11 Android framework/system library (libion.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libjpeg.so | so | 292448 | A11 Android framework/system library (libjpeg.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/liblog.so | so | 51048 | A11 Android framework/system library (liblog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/liblzma.so | so | 110848 | A11 Android framework/system library (liblzma.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia.so | so | 417888 | A11 Android framework/system library (libmedia.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_codeclist.so | so | 39664 | A11 Android framework/system library (libmedia_codeclist.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_helper.so | so | 73072 | A11 Android framework/system library (libmedia_helper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_jni_utils.so | so | 8224 | A11 Android framework/system library (libmedia_jni_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_omx.so | so | 126432 | A11 Android framework/system library (libmedia_omx.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmedia_omx_client.so | so | 12624 | A11 Android framework/system library (libmedia_omx_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediadrm.so | so | 140712 | A11 Android framework/system library (libmediadrm.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediadrmmetrics_lite.so | so | 88192 | A11 Android framework/system library (libmediadrmmetrics_lite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediametrics.so | so | 55776 | A11 Android framework/system library (libmediametrics.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediandk.so | so | 114072 | A11 Android framework/system library (libmediandk.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediandk_utils.so | so | 4128 | A11 Android framework/system library (libmediandk_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmediautils.so | so | 157680 | A11 Android framework/system library (libmediautils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmeminfo.so | so | 41392 | A11 Android framework/system library (libmeminfo.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmemtrack.so | so | 12384 | A11 Android framework/system library (libmemtrack.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libmemunreachable.so | so | 143208 | A11 Android framework/system library (libmemunreachable.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libminikin.so | so | 131576 | A11 Android framework/system library (libminikin.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativebridge_lazy.so | so | 8216 | A11 Android framework/system library (libnativebridge_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativedisplay.so | so | 58632 | A11 Android framework/system library (libnativedisplay.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativehelper.so | so | 20528 | A11 Android framework/system library (libnativehelper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativeloader_lazy.so | so | 8216 | A11 Android framework/system library (libnativeloader_lazy.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnativewindow.so | so | 20528 | A11 Android framework/system library (libnativewindow.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnblog.so | so | 145080 | A11 Android framework/system library (libnblog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetd_client.so | so | 20568 | A11 Android framework/system library (libnetd_client.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetdbpf.so | so | 74568 | A11 Android framework/system library (libnetdbpf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libnetdutils.so | so | 58176 | A11 Android framework/system library (libnetdutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpackagelistparser.so | so | 8224 | A11 Android framework/system library (libpackagelistparser.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpcre2.so | so | 266712 | A11 Android framework/system library (libpcre2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpdfium.so | so | 5103616 | A11 Android framework/system library (libpdfium.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpdx_default_transport.so | so | 115960 | A11 Android framework/system library (libpdx_default_transport.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpiex.so | so | 74640 | A11 Android framework/system library (libpiex.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libpng.so | so | 160008 | A11 Android framework/system library (libpng.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprocessgroup.so | so | 186272 | A11 Android framework/system library (libprocessgroup.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprocinfo.so | so | 12336 | A11 Android framework/system library (libprocinfo.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libprotobuf-cpp-lite.so | so | 354768 | A11 Android framework/system library (libprotobuf-cpp-lite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libselinux.so | so | 74592 | A11 Android framework/system library (libselinux.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsensor.so | so | 70576 | A11 Android framework/system library (libsensor.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsfplugin_ccodec.so | so | 408600 | A11 Android framework/system library (libsfplugin_ccodec.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsfplugin_ccodec_utils.so | so | 208328 | A11 Android framework/system library (libsfplugin_ccodec_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libspeexresampler.so | so | 16576 | A11 Android framework/system library (libspeexresampler.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsqlite.so | so | 884728 | A11 Android framework/system library (libsqlite.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright.so | so | 1072272 | A11 Android framework/system library (libstagefright.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_bufferpool@2.0.1.so | so | 133952 | A11 Android framework/system library (libstagefright_bufferpool@2.0.1.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_bufferqueue_helper.so | so | 62976 | A11 Android framework/system library (libstagefright_bufferqueue_helper.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_codecbase.so | so | 20608 | A11 Android framework/system library (libstagefright_codecbase.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_foundation.so | so | 129104 | A11 Android framework/system library (libstagefright_foundation.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_framecapture_utils.so | so | 132608 | A11 Android framework/system library (libstagefright_framecapture_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_omx.so | so | 213992 | A11 Android framework/system library (libstagefright_omx.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_omx_utils.so | so | 12536 | A11 Android framework/system library (libstagefright_omx_utils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstagefright_xmlparser.so | so | 73880 | A11 Android framework/system library (libstagefright_xmlparser.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatslog.so | so | 40992 | A11 Android framework/system library (libstatslog.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatspull.so | so | 190860 | A11 Android framework/system library (libstatspull.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libstatssocket.so | so | 11604 | A11 Android framework/system library (libstatssocket.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libsync.so | so | 8224 | A11 Android framework/system library (libsync.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libtimeinstate.so | so | 36928 | A11 Android framework/system library (libtimeinstate.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libtinyxml2.so | so | 54944 | A11 Android framework/system library (libtinyxml2.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libui.so | so | 226040 | A11 Android framework/system library (libui.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libunwindstack.so | so | 352040 | A11 Android framework/system library (libunwindstack.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libusbhost.so | so | 16424 | A11 Android framework/system library (libusbhost.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libutils.so | so | 87488 | A11 Android framework/system library (libutils.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvibrator.so | so | 37000 | A11 Android framework/system library (libvibrator.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvintf.so | so | 415840 | A11 Android framework/system library (libvintf.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvndksupport.so | so | 8224 | A11 Android framework/system library (libvndksupport.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libvulkan.so | so | 118624 | A11 Android framework/system library (libvulkan.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libz.so | so | 90544 | A11 Android framework/system library (libz.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/libziparchive.so | so | 44056 | A11 Android framework/system library (libziparchive.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/androidlibs/server_configurable_flags.so | so | 12352 | A11 Android framework/system library (server_configurable_flags.so) | Android/QNX binder/HALs | 4.3 system/lib counterpart; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/apache-xml.jar | jar | 1132283 | A11 runtime jar/library (apache-xml.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.art | art | 12288 | A11 APEX core/ART payload (boot-apache-xml.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.oat | oat | 29348 | A11 APEX core/ART payload (boot-apache-xml.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-apache-xml.vdex | vdex | 1229 | A11 APEX core/ART payload (boot-apache-xml.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.art | art | 90112 | A11 APEX core/ART payload (boot-bouncycastle.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.oat | oat | 119672 | A11 APEX core/ART payload (boot-bouncycastle.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-bouncycastle.vdex | vdex | 2043 | A11 APEX core/ART payload (boot-bouncycastle.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.art | art | 270336 | A11 APEX core/ART payload (boot-core-icu4j.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.oat | oat | 864824 | A11 APEX core/ART payload (boot-core-icu4j.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-icu4j.vdex | vdex | 2883 | A11 APEX core/ART payload (boot-core-icu4j.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.art | art | 114688 | A11 APEX core/ART payload (boot-core-libart.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.oat | oat | 352904 | A11 APEX core/ART payload (boot-core-libart.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-core-libart.vdex | vdex | 865 | A11 APEX core/ART payload (boot-core-libart.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.art | art | 90112 | A11 APEX core/ART payload (boot-ext.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.oat | oat | 108488 | A11 APEX core/ART payload (boot-ext.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ext.vdex | vdex | 126 | A11 APEX core/ART payload (boot-ext.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.art | art | 8192 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.oat | oat | 17056 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework-atb-backward-compatibility.vdex | vdex | 41 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.art | art | 3575808 | A11 APEX core/ART payload (boot-framework.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.oat | oat | 10121140 | A11 APEX core/ART payload (boot-framework.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-framework.vdex | vdex | 37848 | A11 APEX core/ART payload (boot-framework.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.art | art | 49152 | A11 APEX core/ART payload (boot-ims-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.oat | oat | 17056 | A11 APEX core/ART payload (boot-ims-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-ims-common.vdex | vdex | 159 | A11 APEX core/ART payload (boot-ims-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.art | art | 73728 | A11 APEX core/ART payload (boot-okhttp.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.oat | oat | 224824 | A11 APEX core/ART payload (boot-okhttp.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-okhttp.vdex | vdex | 395 | A11 APEX core/ART payload (boot-okhttp.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.art | art | 462848 | A11 APEX core/ART payload (boot-telephony-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.oat | oat | 41636 | A11 APEX core/ART payload (boot-telephony-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-telephony-common.vdex | vdex | 2815 | A11 APEX core/ART payload (boot-telephony-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.art | art | 180224 | A11 APEX core/ART payload (boot-voip-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.oat | oat | 33816 | A11 APEX core/ART payload (boot-voip-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot-voip-common.vdex | vdex | 1109 | A11 APEX core/ART payload (boot-voip-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.art | art | 765952 | A11 APEX core/ART payload (boot.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.oat | oat | 2792064 | A11 APEX core/ART payload (boot.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/boot.vdex | vdex | 7125 | A11 APEX core/ART payload (boot.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/bouncycastle.jar | jar | 1279638 | A11 runtime jar/library (bouncycastle.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-icu4j.jar | jar | 2324694 | A11 runtime jar/library (core-icu4j.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-libart.jar | jar | 610242 | A11 runtime jar/library (core-libart.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/core-oj.jar | jar | 4416822 | A11 runtime jar/library (core-oj.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/okhttp.jar | jar | 374966 | A11 runtime jar/library (okhttp.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.art | art | 12288 | A11 APEX core/ART payload (boot-apache-xml.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.oat | oat | 29348 | A11 APEX core/ART payload (boot-apache-xml.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-apache-xml.vdex | vdex | 1229 | A11 APEX core/ART payload (boot-apache-xml.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.art | art | 90112 | A11 APEX core/ART payload (boot-bouncycastle.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.oat | oat | 119672 | A11 APEX core/ART payload (boot-bouncycastle.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-bouncycastle.vdex | vdex | 2043 | A11 APEX core/ART payload (boot-bouncycastle.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.art | art | 270336 | A11 APEX core/ART payload (boot-core-icu4j.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.oat | oat | 864824 | A11 APEX core/ART payload (boot-core-icu4j.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-icu4j.vdex | vdex | 2883 | A11 APEX core/ART payload (boot-core-icu4j.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.art | art | 114688 | A11 APEX core/ART payload (boot-core-libart.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.oat | oat | 352904 | A11 APEX core/ART payload (boot-core-libart.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-core-libart.vdex | vdex | 865 | A11 APEX core/ART payload (boot-core-libart.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.art | art | 90112 | A11 APEX core/ART payload (boot-ext.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.oat | oat | 108488 | A11 APEX core/ART payload (boot-ext.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ext.vdex | vdex | 126 | A11 APEX core/ART payload (boot-ext.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.art | art | 8192 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.oat | oat | 17056 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework-atb-backward-compatibility.vdex | vdex | 41 | A11 APEX core/ART payload (boot-framework-atb-backward-compatibility.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.art | art | 3575808 | A11 APEX core/ART payload (boot-framework.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.oat | oat | 10121140 | A11 APEX core/ART payload (boot-framework.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-framework.vdex | vdex | 37848 | A11 APEX core/ART payload (boot-framework.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.art | art | 49152 | A11 APEX core/ART payload (boot-ims-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.oat | oat | 17056 | A11 APEX core/ART payload (boot-ims-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-ims-common.vdex | vdex | 159 | A11 APEX core/ART payload (boot-ims-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.art | art | 73728 | A11 APEX core/ART payload (boot-okhttp.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.oat | oat | 224824 | A11 APEX core/ART payload (boot-okhttp.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-okhttp.vdex | vdex | 395 | A11 APEX core/ART payload (boot-okhttp.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.art | art | 462848 | A11 APEX core/ART payload (boot-telephony-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.oat | oat | 41636 | A11 APEX core/ART payload (boot-telephony-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-telephony-common.vdex | vdex | 2815 | A11 APEX core/ART payload (boot-telephony-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.art | art | 180224 | A11 APEX core/ART payload (boot-voip-common.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.oat | oat | 33816 | A11 APEX core/ART payload (boot-voip-common.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot-voip-common.vdex | vdex | 1109 | A11 APEX core/ART payload (boot-voip-common.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.art | art | 765952 | A11 APEX core/ART payload (boot.art) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.oat | oat | 2792064 | A11 APEX core/ART payload (boot.oat) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/javalib/arm/boot.vdex | vdex | 7125 | A11 APEX core/ART payload (boot.vdex) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/lib/libart.so | so | 7160168 | A11 APEX core/ART payload (libart.so) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/apexroot/com.android.art/lib/libartbase.so | so | 468944 | A11 APEX core/ART payload (libartbase.so) | ART/core jars/oat/vdex | 4.3 core.jar/framework/ART; A11-specific | A11-CORE |  |
| top/libs/ld-android.so | so | 1684 | A11 ART/runtime library (ld-android.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libandroid_servers.so | so | 32912 | A11 ART/runtime library (libandroid_servers.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libandroidio.so | so | 8240 | A11 ART/runtime library (libandroidio.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libart.so | so | 7160168 | A11 ART/runtime library (libart.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartbase.so | so | 468944 | A11 ART/runtime library (libartbase.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartpalette-system.so | so | 12344 | A11 ART/runtime library (libartpalette-system.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libartpalette.so | so | 8216 | A11 ART/runtime library (libartpalette.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libbacktrace.so | so | 118552 | A11 ART/runtime library (libbacktrace.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libbase.so | so | 176896 | A11 ART/runtime library (libbase.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libc++.so | so | 513464 | A11 ART/runtime library (libc++.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcgrouprc.so | so | 12344 | A11 ART/runtime library (libcgrouprc.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcrypto.so | so | 860560 | A11 ART/runtime library (libcrypto.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libcutils.so | so | 54360 | A11 ART/runtime library (libcutils.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile.so | so | 290144 | A11 ART/runtime library (libdexfile.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile.so.orig | so | 290144 | A11 ART/runtime library (libdexfile.so.orig) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile_external.so | so | 16488 | A11 ART/runtime library (libdexfile_external.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdexfile_support.so | so | 8320 | A11 ART/runtime library (libdexfile_support.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdl.so | so | 5696 | A11 ART/runtime library (libdl.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libdl_android.so | so | 3380 | A11 ART/runtime library (libdl_android.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libexpat.so | so | 100976 | A11 ART/runtime library (libexpat.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicu_jni.so | so | 38176 | A11 ART/runtime library (libicu_jni.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicui18n.so | so | 1864544 | A11 ART/runtime library (libicui18n.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libicuuc.so | so | 1352392 | A11 ART/runtime library (libicuuc.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libjavacore.so | so | 178864 | A11 ART/runtime library (libjavacore.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libjavacrypto.so | so | 232624 | A11 ART/runtime library (libjavacrypto.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/liblog.so | so | 51048 | A11 ART/runtime library (liblog.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/liblzma.so | so | 110848 | A11 ART/runtime library (liblzma.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libm.so | so | 124224 | A11 ART/runtime library (libm.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativebridge.so | so | 12352 | A11 ART/runtime library (libnativebridge.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativehelper.so | so | 20528 | A11 ART/runtime library (libnativehelper.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libnativeloader.so | so | 149304 | A11 ART/runtime library (libnativeloader.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libopenjdk.so | so | 161392 | A11 ART/runtime library (libopenjdk.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libopenjdkjvm.so | so | 28760 | A11 ART/runtime library (libopenjdkjvm.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libprocessgroup.so | so | 186272 | A11 ART/runtime library (libprocessgroup.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libprofile.so | so | 229944 | A11 ART/runtime library (libprofile.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libsigchain.so | so | 16416 | A11 ART/runtime library (libsigchain.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libssl.so | so | 236672 | A11 ART/runtime library (libssl.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libtombstoned_client.so | so | 16432 | A11 ART/runtime library (libtombstoned_client.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libunwindstack.so | so | 352040 | A11 ART/runtime library (libunwindstack.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libz.so | so | 90544 | A11 ART/runtime library (libz.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/libs/libziparchive.so | so | 45600 | A11 ART/runtime library (libziparchive.so) | QNX loader/libc; ART | 4.3 libdvm/libbcc/ART; A11-specific | A11-CORE |  |
| top/perm/framework-permission.jar | jar | 874 | A11 runtime jar/library (framework-permission.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/perm/service-permission.jar | jar | 13778 | A11 runtime jar/library (service-permission.jar) | ART/framework; binder/QNX for libart | 4.3 framework.jar/services.jar/ext/etc; libdvm/ART | A11-CORE |  |
| top/servlibs/android.frameworks.bufferhub@1.0.so | so | 108576 | A11 system_server/service library (android.frameworks.bufferhub@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.schedulerservice@1.0.so | so | 64440 | A11 system_server/service library (android.frameworks.schedulerservice@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.sensorservice@1.0.so | so | 192352 | A11 system_server/service library (android.frameworks.sensorservice@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.frameworks.stats@1.0.so | so | 102248 | A11 system_server/service library (android.frameworks.stats@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.audio.common@2.0.so | so | 8224 | A11 system_server/service library (android.hardware.audio.common@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.broadcastradio@1.0.so | so | 217584 | A11 system_server/service library (android.hardware.broadcastradio@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.broadcastradio@1.1.so | so | 253248 | A11 system_server/service library (android.hardware.broadcastradio@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.cas.native@1.0.so | so | 73288 | A11 system_server/service library (android.hardware.cas.native@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.cas@1.0.so | so | 204392 | A11 system_server/service library (android.hardware.cas@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.common-V1-ndk_platform.so | so | 8232 | A11 system_server/service library (android.hardware.common-V1-ndk_platform.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore-utils.so | so | 8232 | A11 system_server/service library (android.hardware.configstore-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore@1.0.so | so | 111992 | A11 system_server/service library (android.hardware.configstore@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.configstore@1.1.so | so | 90920 | A11 system_server/service library (android.hardware.configstore@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.contexthub@1.0.so | so | 133248 | A11 system_server/service library (android.hardware.contexthub@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.0.so | so | 337856 | A11 system_server/service library (android.hardware.drm@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.1.so | so | 222704 | A11 system_server/service library (android.hardware.drm@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.2.so | so | 338408 | A11 system_server/service library (android.hardware.drm@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.drm@1.3.so | so | 123104 | A11 system_server/service library (android.hardware.drm@1.3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.measurement_corrections@1.0.so | so | 103928 | A11 system_server/service library (android.hardware.gnss.measurement_corrections@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.measurement_corrections@1.1.so | so | 73056 | A11 system_server/service library (android.hardware.gnss.measurement_corrections@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss.visibility_control@1.0.so | so | 103976 | A11 system_server/service library (android.hardware.gnss.visibility_control@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@1.0.so | so | 834048 | A11 system_server/service library (android.hardware.gnss@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@1.1.so | so | 279920 | A11 system_server/service library (android.hardware.gnss@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@2.0.so | so | 567424 | A11 system_server/service library (android.hardware.gnss@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.gnss@2.1.so | so | 431000 | A11 system_server/service library (android.hardware.gnss@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@2.0.so | so | 68872 | A11 system_server/service library (android.hardware.graphics.allocator@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@3.0.so | so | 68872 | A11 system_server/service library (android.hardware.graphics.allocator@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.allocator@4.0.so | so | 64560 | A11 system_server/service library (android.hardware.graphics.allocator@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.bufferqueue@1.0.so | so | 188808 | A11 system_server/service library (android.hardware.graphics.bufferqueue@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.bufferqueue@2.0.so | so | 167536 | A11 system_server/service library (android.hardware.graphics.bufferqueue@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common-V1-ndk_platform.so | so | 16504 | A11 system_server/service library (android.hardware.graphics.common-V1-ndk_platform.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.0.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.1.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.common@1.2.so | so | 4120 | A11 system_server/service library (android.hardware.graphics.common@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@2.0.so | so | 77424 | A11 system_server/service library (android.hardware.graphics.mapper@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@2.1.so | so | 82104 | A11 system_server/service library (android.hardware.graphics.mapper@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@3.0.so | so | 85984 | A11 system_server/service library (android.hardware.graphics.mapper@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.graphics.mapper@4.0.so | so | 115712 | A11 system_server/service library (android.hardware.graphics.mapper@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.input.classifier@1.0.so | so | 68584 | A11 system_server/service library (android.hardware.input.classifier@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.input.common@1.0.so | so | 8224 | A11 system_server/service library (android.hardware.input.common@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.ir@1.0.so | so | 64608 | A11 system_server/service library (android.hardware.ir@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@3.0.so | so | 128184 | A11 system_server/service library (android.hardware.keymaster@3.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@4.0.so | so | 153624 | A11 system_server/service library (android.hardware.keymaster@4.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.keymaster@4.1.so | so | 103648 | A11 system_server/service library (android.hardware.keymaster@4.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.light@2.0.so | so | 64608 | A11 system_server/service library (android.hardware.light@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.bufferpool@2.0.so | so | 167032 | A11 system_server/service library (android.hardware.media.bufferpool@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.c2@1.0.so | so | 459960 | A11 system_server/service library (android.hardware.media.c2@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.c2@1.1.so | so | 151952 | A11 system_server/service library (android.hardware.media.c2@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media.omx@1.0.so | so | 364560 | A11 system_server/service library (android.hardware.media.omx@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.media@1.0.so | so | 4120 | A11 system_server/service library (android.hardware.media@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.memtrack@1.0.so | so | 64560 | A11 system_server/service library (android.hardware.memtrack@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power-V1-cpp.so | so | 26864 | A11 system_server/service library (android.hardware.power-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power.stats@1.0.so | so | 90216 | A11 system_server/service library (android.hardware.power.stats@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power@1.0.so | so | 72896 | A11 system_server/service library (android.hardware.power@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.power@1.1.so | so | 77608 | A11 system_server/service library (android.hardware.power@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@1.0.so | so | 94168 | A11 system_server/service library (android.hardware.sensors@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@2.0.so | so | 133648 | A11 system_server/service library (android.hardware.sensors@2.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.sensors@2.1.so | so | 130512 | A11 system_server/service library (android.hardware.sensors@2.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.thermal@1.0.so | so | 73184 | A11 system_server/service library (android.hardware.thermal@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.tv.cec@1.0.so | so | 133576 | A11 system_server/service library (android.hardware.tv.cec@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.tv.input@1.0.so | so | 104360 | A11 system_server/service library (android.hardware.tv.input@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator-V1-cpp.so | so | 50096 | A11 system_server/service library (android.hardware.vibrator-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.0.so | so | 72944 | A11 system_server/service library (android.hardware.vibrator@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.1.so | so | 73472 | A11 system_server/service library (android.hardware.vibrator@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.2.so | so | 78112 | A11 system_server/service library (android.hardware.vibrator@1.2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vibrator@1.3.so | so | 91056 | A11 system_server/service library (android.hardware.vibrator@1.3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hardware.vr@1.0.so | so | 60344 | A11 system_server/service library (android.hardware.vr@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.allocator@1.0.so | so | 68872 | A11 system_server/service library (android.hidl.allocator@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.memory.token@1.0.so | so | 64560 | A11 system_server/service library (android.hidl.memory.token@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.memory@1.0.so | so | 108264 | A11 system_server/service library (android.hidl.memory@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.safe_union@1.0.so | so | 4120 | A11 system_server/service library (android.hidl.safe_union@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.token@1.0-utils.so | so | 12472 | A11 system_server/service library (android.hidl.token@1.0-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.hidl.token@1.0.so | so | 72848 | A11 system_server/service library (android.hidl.token@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/android.system.suspend@1.0.so | so | 95744 | A11 system_server/service library (android.system.suspend@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/capture_state_listener-aidl-V1-cpp.so | so | 22488 | A11 system_server/service library (capture_state_listener-aidl-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libEGL.so | so | 156080 | A11 system_server/service library (libEGL.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libETC1.so | so | 12320 | A11 system_server/service library (libETC1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv1_CM.so | so | 24600 | A11 system_server/service library (libGLESv1_CM.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv2.so | so | 69656 | A11 system_server/service library (libGLESv2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libGLESv3.so | so | 69656 | A11 system_server/service library (libGLESv3.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libRScpp.so | so | 230232 | A11 system_server/service library (libRScpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libSurfaceFlingerProp.so | so | 87416 | A11 system_server/service library (libSurfaceFlingerProp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libadb_pairing_connection.so | so | 1552 | A11 system_server/service library (libadb_pairing_connection.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libadb_pairing_server.so | so | 1764 | A11 system_server/service library (libadb_pairing_server.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_runtime.so | so | 1307424 | A11 system_server/service library (libandroid_runtime.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_runtime_lazy.so | so | 8224 | A11 system_server/service library (libandroid_runtime_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroid_servers.so | so | 580304 | A11 system_server/service library (libandroid_servers.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroidfw.so | so | 339240 | A11 system_server/service library (libandroidfw.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libandroidicu.so | so | 155712 | A11 system_server/service library (libandroidicu.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libappfuse.so | so | 41112 | A11 system_server/service library (libappfuse.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libasyncio.so | so | 4120 | A11 system_server/service library (libasyncio.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudioclient.so | so | 508864 | A11 system_server/service library (libaudioclient.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiofoundation.so | so | 59000 | A11 system_server/service library (libaudiofoundation.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiomanager.so | so | 17480 | A11 system_server/service library (libaudiomanager.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudiopolicy.so | so | 16536 | A11 system_server/service library (libaudiopolicy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libaudioutils.so | so | 103104 | A11 system_server/service library (libaudioutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbacktrace.so | so | 118552 | A11 system_server/service library (libbacktrace.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbase.so | so | 176896 | A11 system_server/service library (libbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbfqio.so | so | 8224 | A11 system_server/service library (libbfqio.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbinder.so | so | 509184 | A11 system_server/service library (libbinder.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbinder_ndk.so | so | 50544 | A11 system_server/service library (libbinder_ndk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbpf.so | so | 30184 | A11 system_server/service library (libbpf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbpf_android.so | so | 41360 | A11 system_server/service library (libbpf_android.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbufferhub.so | so | 45576 | A11 system_server/service library (libbufferhub.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libbufferhubqueue.so | so | 86992 | A11 system_server/service library (libbufferhubqueue.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libc++.so | so | 513464 | A11 system_server/service library (libc++.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcamera_client.so | so | 320536 | A11 system_server/service library (libcamera_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcamera_metadata.so | so | 40840 | A11 system_server/service library (libcamera_metadata.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcap.so | so | 12632 | A11 system_server/service library (libcap.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcgrouprc.so | so | 12344 | A11 system_server/service library (libcgrouprc.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2.so | so | 4120 | A11 system_server/service library (libcodec2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_client.so | so | 108968 | A11 system_server/service library (libcodec2_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_hidl_client@1.0.so | so | 82176 | A11 system_server/service library (libcodec2_hidl_client@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_hidl_client@1.1.so | so | 4120 | A11 system_server/service library (libcodec2_hidl_client@1.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcodec2_vndk.so | so | 456544 | A11 system_server/service library (libcodec2_vndk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcrypto.so | so | 860560 | A11 system_server/service library (libcrypto.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libcutils.so | so | 54360 | A11 system_server/service library (libcutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdataloader.so | so | 49448 | A11 system_server/service library (libdataloader.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdatasource.so | so | 51888 | A11 system_server/service library (libdatasource.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdebuggerd_client.so | so | 33208 | A11 system_server/service library (libdebuggerd_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdexfile_support.so | so | 8320 | A11 system_server/service library (libdexfile_support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdl_android.so | so | 1540 | A11 system_server/service library (libdl_android.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libdng_sdk.so | so | 587208 | A11 system_server/service library (libdng_sdk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libexpat.so | so | 100976 | A11 system_server/service library (libexpat.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libfmq.so | so | 12336 | A11 system_server/service library (libfmq.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libft2.so | so | 590336 | A11 system_server/service library (libft2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgralloctypes.so | so | 53600 | A11 system_server/service library (libgralloctypes.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgraphicsenv.so | so | 43272 | A11 system_server/service library (libgraphicsenv.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libgui.so | so | 798632 | A11 system_server/service library (libgui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhardware.so | so | 8224 | A11 system_server/service library (libhardware.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhardware_legacy.so | so | 16440 | A11 system_server/service library (libhardware_legacy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libharfbuzz_ng.so | so | 721688 | A11 system_server/service library (libharfbuzz_ng.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libheif.so | so | 26488 | A11 system_server/service library (libheif.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidl-gen-utils.so | so | 41360 | A11 system_server/service library (libhidl-gen-utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlallocatorutils.so | so | 8224 | A11 system_server/service library (libhidlallocatorutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlbase.so | so | 580016 | A11 system_server/service library (libhidlbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhidlmemory.so | so | 16976 | A11 system_server/service library (libhidlmemory.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libhwui.so | so | 6413072 | A11 system_server/service library (libhwui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libicui18n.so | so | 1864544 | A11 system_server/service library (libicui18n.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libicuuc.so | so | 1352392 | A11 system_server/service library (libicuuc.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libimg_utils.so | so | 60296 | A11 system_server/service library (libimg_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libincfs.so | so | 98832 | A11 system_server/service library (libincfs.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinput.so | so | 177208 | A11 system_server/service library (libinput.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputflinger.so | so | 245984 | A11 system_server/service library (libinputflinger.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputflinger_base.so | so | 25288 | A11 system_server/service library (libinputflinger_base.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputreader.so | so | 234552 | A11 system_server/service library (libinputreader.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputreporter.so | so | 8416 | A11 system_server/service library (libinputreporter.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libinputservice.so | so | 54784 | A11 system_server/service library (libinputservice.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libion.so | so | 8224 | A11 system_server/service library (libion.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libjpeg.so | so | 292448 | A11 system_server/service library (libjpeg.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeymaster4_1support.so | so | 94016 | A11 system_server/service library (libkeymaster4_1support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeymaster4support.so | so | 70840 | A11 system_server/service library (libkeymaster4support.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore-attestation-application-id.so | so | 44144 | A11 system_server/service library (libkeystore-attestation-application-id.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_aidl.so | so | 128384 | A11 system_server/service library (libkeystore_aidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_binder.so | so | 84016 | A11 system_server/service library (libkeystore_binder.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libkeystore_parcelables.so | so | 20792 | A11 system_server/service library (libkeystore_parcelables.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/liblog.so | so | 51048 | A11 system_server/service library (liblog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/liblzma.so | so | 110848 | A11 system_server/service library (liblzma.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia.so | so | 417888 | A11 system_server/service library (libmedia.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_codeclist.so | so | 39664 | A11 system_server/service library (libmedia_codeclist.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_helper.so | so | 73072 | A11 system_server/service library (libmedia_helper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_jni_utils.so | so | 8224 | A11 system_server/service library (libmedia_jni_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_omx.so | so | 126432 | A11 system_server/service library (libmedia_omx.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmedia_omx_client.so | so | 12624 | A11 system_server/service library (libmedia_omx_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediadrm.so | so | 140712 | A11 system_server/service library (libmediadrm.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediadrmmetrics_lite.so | so | 88192 | A11 system_server/service library (libmediadrmmetrics_lite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediametrics.so | so | 55776 | A11 system_server/service library (libmediametrics.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediandk.so | so | 114072 | A11 system_server/service library (libmediandk.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediandk_utils.so | so | 4128 | A11 system_server/service library (libmediandk_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmediautils.so | so | 157680 | A11 system_server/service library (libmediautils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmeminfo.so | so | 41392 | A11 system_server/service library (libmeminfo.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmemtrack.so | so | 12384 | A11 system_server/service library (libmemtrack.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmemunreachable.so | so | 143208 | A11 system_server/service library (libmemunreachable.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libminikin.so | so | 131576 | A11 system_server/service library (libminikin.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libmtp.so | so | 142976 | A11 system_server/service library (libmtp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativebridge_lazy.so | so | 8216 | A11 system_server/service library (libnativebridge_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativedisplay.so | so | 58632 | A11 system_server/service library (libnativedisplay.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativehelper.so | so | 20528 | A11 system_server/service library (libnativehelper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativeloader_lazy.so | so | 8216 | A11 system_server/service library (libnativeloader_lazy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnativewindow.so | so | 20528 | A11 system_server/service library (libnativewindow.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnblog.so | so | 145080 | A11 system_server/service library (libnblog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetd_client.so | so | 20568 | A11 system_server/service library (libnetd_client.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetdbpf.so | so | 74568 | A11 system_server/service library (libnetdbpf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetdutils.so | so | 58176 | A11 system_server/service library (libnetdutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libnetutils.so | so | 24680 | A11 system_server/service library (libnetutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpackagelistparser.so | so | 8224 | A11 system_server/service library (libpackagelistparser.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpcre2.so | so | 266712 | A11 system_server/service library (libpcre2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpdfium.so | so | 5103616 | A11 system_server/service library (libpdfium.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpdx_default_transport.so | so | 115960 | A11 system_server/service library (libpdx_default_transport.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpiex.so | so | 74640 | A11 system_server/service library (libpiex.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpng.so | so | 160008 | A11 system_server/service library (libpng.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprocessgroup.so | so | 186272 | A11 system_server/service library (libprocessgroup.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprocinfo.so | so | 12336 | A11 system_server/service library (libprocinfo.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprotobuf-cpp-lite.so | so | 354768 | A11 system_server/service library (libprotobuf-cpp-lite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libprotoutil.so | so | 33640 | A11 system_server/service library (libprotoutil.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libpsi.so | so | 8240 | A11 system_server/service library (libpsi.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libschedulerservicehidl.so | so | 12848 | A11 system_server/service library (libschedulerservicehidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libselinux.so | so | 74592 | A11 system_server/service library (libselinux.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensor.so | so | 70576 | A11 system_server/service library (libsensor.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorprivacy.so | so | 36904 | A11 system_server/service library (libsensorprivacy.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorservice.so | so | 187648 | A11 system_server/service library (libsensorservice.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsensorservicehidl.so | so | 42880 | A11 system_server/service library (libsensorservicehidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsfplugin_ccodec.so | so | 408600 | A11 system_server/service library (libsfplugin_ccodec.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsfplugin_ccodec_utils.so | so | 208328 | A11 system_server/service library (libsfplugin_ccodec_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libspeexresampler.so | so | 16576 | A11 system_server/service library (libspeexresampler.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsqlite.so | so | 884728 | A11 system_server/service library (libsqlite.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright.so | so | 1072272 | A11 system_server/service library (libstagefright.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_bufferpool@2.0.1.so | so | 133952 | A11 system_server/service library (libstagefright_bufferpool@2.0.1.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_bufferqueue_helper.so | so | 62976 | A11 system_server/service library (libstagefright_bufferqueue_helper.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_codecbase.so | so | 20608 | A11 system_server/service library (libstagefright_codecbase.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_foundation.so | so | 129104 | A11 system_server/service library (libstagefright_foundation.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_framecapture_utils.so | so | 132608 | A11 system_server/service library (libstagefright_framecapture_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_omx.so | so | 213992 | A11 system_server/service library (libstagefright_omx.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_omx_utils.so | so | 12536 | A11 system_server/service library (libstagefright_omx_utils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstagefright_xmlparser.so | so | 73880 | A11 system_server/service library (libstagefright_xmlparser.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatshidl.so | so | 17088 | A11 system_server/service library (libstatshidl.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatslog.so | so | 40992 | A11 system_server/service library (libstatslog.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatspull.so | so | 190860 | A11 system_server/service library (libstatspull.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libstatssocket.so | so | 11604 | A11 system_server/service library (libstatssocket.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libsync.so | so | 8224 | A11 system_server/service library (libsync.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtimeinstate.so | so | 36928 | A11 system_server/service library (libtimeinstate.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtinyalsa.so | so | 24968 | A11 system_server/service library (libtinyalsa.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libtinyxml2.so | so | 54944 | A11 system_server/service library (libtinyxml2.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libui.so | so | 226040 | A11 system_server/service library (libui.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libunwindstack.so | so | 352040 | A11 system_server/service library (libunwindstack.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libusbhost.so | so | 16424 | A11 system_server/service library (libusbhost.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libutils.so | so | 87488 | A11 system_server/service library (libutils.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvibrator.so | so | 37000 | A11 system_server/service library (libvibrator.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvintf.so | so | 415840 | A11 system_server/service library (libvintf.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvndksupport.so | so | 8224 | A11 system_server/service library (libvndksupport.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libvulkan.so | so | 118624 | A11 system_server/service library (libvulkan.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libz.so | so | 90544 | A11 system_server/service library (libz.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/libziparchive.so | so | 45600 | A11 system_server/service library (libziparchive.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/server_configurable_flags.so | so | 12352 | A11 system_server/service library (server_configurable_flags.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/service.incremental.so | so | 764424 | A11 system_server/service library (service.incremental.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/suspend_control_aidl_interface-V1-cpp.so | so | 36960 | A11 system_server/service library (suspend_control_aidl_interface-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/vendor.lineage.power-V1-cpp.so | so | 22656 | A11 system_server/service library (vendor.lineage.power-V1-cpp.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/servlibs/vendor.lineage.power@1.0.so | so | 2584 | A11 system_server/service library (vendor.lineage.power@1.0.so) | Android/QNX HAL/binder | 4.3 system/lib services; A11-specific | A11-CORE |  |
| top/shim/liba11compat.so | so | 81324 | A11 QNX/bionic compat shim (liba11compat.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libc.so | so | 271776 | A11 QNX/bionic compat shim (libc.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libc.so.orig | so | 271776 | A11 QNX/bionic compat shim (libc.so.orig) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/shim/libqnxbind.so | so | 58480 | A11 QNX/bionic compat shim (libqnxbind.so) | QNX libc/libbinder/libscreen; mmap/exec boundary | 4.3 libbionic.so + QNX native libs; A11-specific | A11-CORE | pathtrust/mmap boundary |
| top/stubs/android.hardware.memtrack@1.0.so | so | 26644 | A11 HAL/EGL/GLES/media stub (android.hardware.memtrack@1.0.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libEGL.so | so | 28852 | A11 HAL/EGL/GLES/media stub (libEGL.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv1_CM.so | so | 54048 | A11 HAL/EGL/GLES/media stub (libGLESv1_CM.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv2.so | so | 172760 | A11 HAL/EGL/GLES/media stub (libGLESv2.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libGLESv3.so | so | 172760 | A11 HAL/EGL/GLES/media stub (libGLESv3.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libandroid_servers.so | so | 32912 | A11 HAL/EGL/GLES/media stub (libandroid_servers.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libappfuse.so | so | 18708 | A11 HAL/EGL/GLES/media stub (libappfuse.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudioclient.so | so | 281480 | A11 HAL/EGL/GLES/media stub (libaudioclient.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudiofoundation.so | so | 35880 | A11 HAL/EGL/GLES/media stub (libaudiofoundation.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libaudiopolicy.so | so | 8324 | A11 HAL/EGL/GLES/media stub (libaudiopolicy.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libbpf.so | so | 8544 | A11 HAL/EGL/GLES/media stub (libbpf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libbpf_android.so | so | 4120 | A11 HAL/EGL/GLES/media stub (libbpf_android.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcamera_client.so | so | 265300 | A11 HAL/EGL/GLES/media stub (libcamera_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcamera_metadata.so | so | 12004 | A11 HAL/EGL/GLES/media stub (libcamera_metadata.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libcodec2_client.so | so | 30492 | A11 HAL/EGL/GLES/media stub (libcodec2_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libdataloader.so | so | 8392 | A11 HAL/EGL/GLES/media stub (libdataloader.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libdebuggerd_client.so | so | 6124 | A11 HAL/EGL/GLES/media stub (libdebuggerd_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libgui.so | so | 537680 | A11 HAL/EGL/GLES/media stub (libgui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhardware_legacy.so | so | 5852 | A11 HAL/EGL/GLES/media stub (libhardware_legacy.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhidlbase.so | so | 388352 | A11 HAL/EGL/GLES/media stub (libhidlbase.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libhwui.so | so | 965380 | A11 HAL/EGL/GLES/media stub (libhwui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libincfs.so | so | 49108 | A11 HAL/EGL/GLES/media stub (libincfs.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libinput.so | so | 177208 | A11 HAL/EGL/GLES/media stub (libinput.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmedia.so | so | 307232 | A11 HAL/EGL/GLES/media stub (libmedia.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmedia_helper.so | so | 61352 | A11 HAL/EGL/GLES/media stub (libmedia_helper.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmediametrics.so | so | 23164 | A11 HAL/EGL/GLES/media stub (libmediametrics.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmediandk.so | so | 47724 | A11 HAL/EGL/GLES/media stub (libmediandk.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmeminfo.so | so | 17468 | A11 HAL/EGL/GLES/media stub (libmeminfo.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmemtrack.so | so | 3492 | A11 HAL/EGL/GLES/media stub (libmemtrack.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libmemunreachable.so | so | 3484 | A11 HAL/EGL/GLES/media stub (libmemunreachable.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnativewindow.so | so | 16192 | A11 HAL/EGL/GLES/media stub (libnativewindow.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetd_client.so | so | 8204 | A11 HAL/EGL/GLES/media stub (libnetd_client.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetdbpf.so | so | 12056 | A11 HAL/EGL/GLES/media stub (libnetdbpf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libnetdutils.so | so | 24460 | A11 HAL/EGL/GLES/media stub (libnetdutils.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libpackagelistparser.so | so | 1932 | A11 HAL/EGL/GLES/media stub (libpackagelistparser.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libpdfium.so | so | 3244 | A11 HAL/EGL/GLES/media stub (libpdfium.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libprocinfo.so | so | 3144 | A11 HAL/EGL/GLES/media stub (libprocinfo.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libselinux.so | so | 10800 | A11 HAL/EGL/GLES/media stub (libselinux.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright.so | so | 628628 | A11 HAL/EGL/GLES/media stub (libstagefright.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright_foundation.so | so | 113240 | A11 HAL/EGL/GLES/media stub (libstagefright_foundation.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstagefright_omx.so | so | 127948 | A11 HAL/EGL/GLES/media stub (libstagefright_omx.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstats_jni.so | so | 8248 | A11 HAL/EGL/GLES/media stub (libstats_jni.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatslog.so | so | 51612 | A11 HAL/EGL/GLES/media stub (libstatslog.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatspull.so | so | 102292 | A11 HAL/EGL/GLES/media stub (libstatspull.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libstatssocket.so | so | 6860 | A11 HAL/EGL/GLES/media stub (libstatssocket.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libui.so | so | 162732 | A11 HAL/EGL/GLES/media stub (libui.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libvintf.so | so | 168704 | A11 HAL/EGL/GLES/media stub (libvintf.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/libvulkan.so | so | 40076 | A11 HAL/EGL/GLES/media stub (libvulkan.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/stubs/server_configurable_flags.so | so | 2252 | A11 HAL/EGL/GLES/media stub (server_configurable_flags.so) | QNX HAL/screen/audio/camera | 4.3 HAL modules; stubs only, not device implementations | A11-GAP | hardware behavior gap |
| top/syslib/libandroidfw.so | so | 339240 | A11 system bridge library (libandroidfw.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libbase.so | so | 176896 | A11 system bridge library (libbase.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libbinder.so | so | 509184 | A11 system bridge library (libbinder.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libc++.so | so | 513464 | A11 system bridge library (libc++.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libcgrouprc.so | so | 12344 | A11 system bridge library (libcgrouprc.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libcutils.so | so | 54360 | A11 system bridge library (libcutils.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libexpat.so | so | 99040 | A11 system bridge library (libexpat.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/liblog.so | so | 51048 | A11 system bridge library (liblog.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libpng.so | so | 157932 | A11 system bridge library (libpng.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libprocessgroup.so | so | 186272 | A11 system bridge library (libprocessgroup.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils.so | so | 87488 | A11 system bridge library (libutils.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils_fixed.so | so | 84352 | A11 system bridge library (libutils_fixed.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libutils_noinit.so | so | 84152 | A11 system bridge library (libutils_noinit.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libvndksupport.so | so | 8224 | A11 system bridge library (libvndksupport.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libz.so | so | 90544 | A11 system bridge library (libz.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| top/syslib/libziparchive.so | so | 45600 | A11 system bridge library (libziparchive.so) | QNX binder/utils/cutils/log | 4.3 libbinder/libutils/libcutils/liblog; do not overwrite stock 4.3 daemon libs | A11-CORE | QNX daemon ABI conflict |
| root/app/A11Home/A11Home.apk | apk | 8631 | A11 system app (A11Home.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/A11Home/A11Home.apk.old | file | 8631 | A11 Home APK backup (.old) | Android app/PM | legacy copy; not needed | A11-LEGACY | delete/ignore |
| root/app/CertInstaller/CertInstaller.apk | apk | 566254 | A11 system app (CertInstaller.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/ExtShared/ExtShared.apk | apk | 12702 | A11 system app (ExtShared.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/KeyChain/KeyChain.apk | apk | 148094 | A11 system app (KeyChain.apk) | Android app/PM; QNX player data | 4.3 system app; A11 lean app set | A11-CORE |  |
| root/app/MapProbe/MapProbe.apk | apk | 8631 | A11 MapProbe test app | Android app/PM | 4.3/test app; A11 dev harness only | A11-OPT | test asset, not user app |
| root/data/misc_de/0/apexdata/com.android.permission/roles.xml | file | 80 | A11 data seed (roles.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/misc_de/0/apexdata/com.android.permission/runtime-permissions.xml | file | 2427 | A11 data seed (runtime-permissions.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/batterystats.bin | file | 1700 | A11 data seed (batterystats.bin) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/display-manager-state.xml.new | file | 368 | A11 data backup (display-manager-state.xml.new) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/entropy.dat | file | 512 | A11 data seed (entropy.dat) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/install_sessions.xml | file | 70 | A11 data seed (install_sessions.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/last-fstrim | file | 0 | A11 data seed (last-fstrim) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/netpolicy.xml | file | 292 | A11 data seed (netpolicy.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/notification_policy.xml | file | 7346 | A11 data seed (notification_policy.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/overlays.xml | file | 82 | A11 data seed (overlays.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/package-watchdog.xml | file | 188 | A11 data seed (package-watchdog.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/packages.list.a11bak | file | 10191 | A11 data backup (packages.list.a11bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.a11bak | file | 328877 | A11 data backup (packages.xml.a11bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.bak | file | 336218 | A11 data backup (packages.xml.bak) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/packages.xml.bak2 | file | 120866 | A11 data backup (packages.xml.bak2) | Android data/PM | stale backup; not needed | A11-LEGACY | delete/ignore |
| root/data/system/recoverablekeystore.db | file | 36864 | A11 data seed (recoverablekeystore.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/screen_on_time | file | 14 | A11 data seed (screen_on_time) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/shortcut_service.xml | file | 114 | A11 data seed (shortcut_service.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/uiderrors.txt | file | 13634 | A11 data seed (uiderrors.txt) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_report.db | file | 16384 | A11 data seed (watchlist_report.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_report.db-journal | file | 0 | A11 data seed (watchlist_report.db-journal) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/watchlist_settings.xml | file | 238 | A11 data seed (watchlist_settings.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/battery-history/0.bin | file | 16 | A11 data seed (0.bin) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/job/jobs.xml | file | 1130 | A11 data seed (jobs.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/syncmanager-log/synclog-2026-11-01.log | file | 154 | A11 data seed (synclog-2026-11-01.log) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0.xml | file | 323 | A11 data seed (0.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/userlist.xml | file | 335 | A11 data seed (userlist.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/app_idle_stats.xml | file | 19305 | A11 data seed (app_idle_stats.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_global.xml | file | 9254 | A11 data seed (settings_global.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_secure.xml | file | 6931 | A11 data seed (settings_secure.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system/users/0/settings_system.xml | file | 3330 | A11 data seed (settings_system.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system_de/0/ConnectivityModuleConnector.xml | file | 127 | A11 data seed (ConnectivityModuleConnector.xml) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/system_de/0/usagestats/pendingevents_1793713812789 | file | 1980 | A11 data seed (pendingevents_1793713812789) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/user_de/0/org.lineageos.lineagesettings/databases/lineagesettings.db | file | 53248 | A11 data seed (lineagesettings.db) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/data/user_de/0/org.lineageos.lineagesettings/databases/lineagesettings.db-journal | file | 0 | A11 data seed (lineagesettings.db-journal) | Android data/PM | 4.3 appdata; A11 /data seed | A11-OPT | seed only; PM writes /data/a11 |
| root/etc/fonts.xml | file | 33537 | A11 system config (fonts.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/public.libraries.txt | file | 8 | A11 system config (public.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sanitizer.libraries.txt | file | 142 | A11 system config (sanitizer.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/vndkcorevariant.libraries.txt | file | 1 | A11 system config (vndkcorevariant.libraries.txt) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.live_wallpaper.xml | file | 1050 | A11 system config (android.software.live_wallpaper.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.nfc.beam.xml | file | 738 | A11 system config (android.software.nfc.beam.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.sip.voip.xml | file | 880 | A11 system config (android.software.sip.voip.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.software.webview.xml | file | 748 | A11 system config (android.software.webview.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.base.xml | file | 777 | A11 system config (android.test.base.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.mock.xml | file | 777 | A11 system config (android.test.mock.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/android.test.runner.xml | file | 781 | A11 system config (android.test.runner.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.documentsui.xml | file | 1216 | A11 system config (com.android.documentsui.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.future.usb.accessory.xml | file | 807 | A11 system config (com.android.future.usb.accessory.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.launcher3.xml | file | 1083 | A11 system config (com.android.launcher3.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.location.provider.xml | file | 801 | A11 system config (com.android.location.provider.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.media.remotedisplay.xml | file | 805 | A11 system config (com.android.media.remotedisplay.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.mediadrm.signer.xml | file | 797 | A11 system config (com.android.mediadrm.signer.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.nfc_extras.xml | file | 787 | A11 system config (com.android.nfc_extras.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/com.android.systemui.xml | file | 4434 | A11 system config (com.android.systemui.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/javax.obex.xml | file | 763 | A11 system config (javax.obex.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.apache.http.legacy.xml | file | 787 | A11 system config (org.apache.http.legacy.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.android.xml | file | 789 | A11 system config (org.lineageos.android.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.audio.xml | file | 1004 | A11 system config (org.lineageos.audio.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.globalactions.xml | file | 1012 | A11 system config (org.lineageos.globalactions.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.hardware.xml | file | 114 | A11 system config (org.lineageos.hardware.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.livedisplay.xml | file | 1010 | A11 system config (org.lineageos.livedisplay.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.performance.xml | file | 1010 | A11 system config (org.lineageos.performance.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.profiles.xml | file | 1006 | A11 system config (org.lineageos.profiles.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.settings.xml | file | 736 | A11 system config (org.lineageos.settings.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/org.lineageos.trust.xml | file | 998 | A11 system config (org.lineageos.trust.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/permissions_com.stevesoltys.seedvault.xml | file | 478 | A11 system config (permissions_com.stevesoltys.seedvault.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/platform.xml | file | 13194 | A11 system config (platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp-permissions-platform.xml | file | 28224 | A11 system config (privapp-permissions-platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp-permissions-qti.xml | file | 229 | A11 system config (privapp-permissions-qti.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.audiofx.xml | file | 1002 | A11 system config (privapp_whitelist_org.lineageos.audiofx.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.lineageparts.xml | file | 1067 | A11 system config (privapp_whitelist_org.lineageos.lineageparts.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.lineagesettings.xml | file | 1066 | A11 system config (privapp_whitelist_org.lineageos.lineagesettings.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/permissions/privapp_whitelist_org.lineageos.updater.xml | file | 1049 | A11 system config (privapp_whitelist_org.lineageos.updater.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/backup.xml | file | 1080 | A11 system config (backup.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/framework-sysconfig.xml | file | 3606 | A11 system config (framework-sysconfig.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/hiddenapi-package-whitelist.xml | file | 3608 | A11 system config (hiddenapi-package-whitelist.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/lineage-sysconfig.xml | file | 1053 | A11 system config (lineage-sysconfig.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/preinstalled-packages-platform-full-base.xml | file | 994 | A11 system config (preinstalled-packages-platform-full-base.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/preinstalled-packages-platform.xml | file | 5206 | A11 system config (preinstalled-packages-platform.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/etc/sysconfig/whitelist_com.stevesoltys.seedvault.xml | file | 264 | A11 system config (whitelist_com.stevesoltys.seedvault.xml) | Android permissions/sysconfig; QNX | 4.3 etc; A11-specific; CA store absent | A11-CORE |  |
| root/fonts/AndroidClock.ttf | file | 4540 | A11 font (AndroidClock.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/CarroisGothicSC-Regular.ttf | file | 40308 | A11 font (CarroisGothicSC-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/ComingSoon.ttf | file | 59136 | A11 font (ComingSoon.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/CutiveMono.ttf | file | 69180 | A11 font (CutiveMono.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DancingScript-Bold.ttf | file | 115568 | A11 font (DancingScript-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DancingScript-Regular.ttf | file | 116580 | A11 font (DancingScript-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSans-Bold.ttf | file | 0 | A11 font (DroidSans-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSans.ttf | file | 0 | A11 font (DroidSans.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/DroidSansMono.ttf | file | 108128 | A11 font (DroidSansMono.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoColorEmoji.ttf | file | 10419948 | A11 font (NotoColorEmoji.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabic-Bold.ttf | file | 115784 | A11 font (NotoNaskhArabic-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabic-Regular.ttf | file | 116716 | A11 font (NotoNaskhArabic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabicUI-Bold.ttf | file | 119356 | A11 font (NotoNaskhArabicUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoNaskhArabicUI-Regular.ttf | file | 120800 | A11 font (NotoNaskhArabicUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAdlam-VF.ttf | file | 103892 | A11 font (NotoSansAdlam-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAhom-Regular.otf | file | 13852 | A11 font (NotoSansAhom-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAnatolianHieroglyphs-Regular.otf | file | 134908 | A11 font (NotoSansAnatolianHieroglyphs-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Bold.otf | file | 14732 | A11 font (NotoSansArmenian-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Medium.otf | file | 14904 | A11 font (NotoSansArmenian-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansArmenian-Regular.otf | file | 14680 | A11 font (NotoSansArmenian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansAvestan-Regular.ttf | file | 11852 | A11 font (NotoSansAvestan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBalinese-Regular.ttf | file | 32084 | A11 font (NotoSansBalinese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBamum-Regular.ttf | file | 133732 | A11 font (NotoSansBamum-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBassaVah-Regular.otf | file | 6332 | A11 font (NotoSansBassaVah-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBatak-Regular.ttf | file | 12808 | A11 font (NotoSansBatak-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Bold.otf | file | 82068 | A11 font (NotoSansBengali-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Medium.otf | file | 88928 | A11 font (NotoSansBengali-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengali-Regular.otf | file | 80044 | A11 font (NotoSansBengali-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Bold.otf | file | 81644 | A11 font (NotoSansBengaliUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Medium.otf | file | 88276 | A11 font (NotoSansBengaliUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBengaliUI-Regular.otf | file | 79608 | A11 font (NotoSansBengaliUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBhaiksuki-Regular.otf | file | 100344 | A11 font (NotoSansBhaiksuki-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBrahmi-Regular.ttf | file | 23652 | A11 font (NotoSansBrahmi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBuginese-Regular.ttf | file | 7844 | A11 font (NotoSansBuginese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansBuhid-Regular.ttf | file | 4896 | A11 font (NotoSansBuhid-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCJK-Regular.ttc | file | 20332200 | A11 font (NotoSansCJK-Regular.ttc) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCanadianAboriginal-Regular.ttf | file | 46420 | A11 font (NotoSansCanadianAboriginal-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCarian-Regular.ttf | file | 6260 | A11 font (NotoSansCarian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansChakma-Regular.otf | file | 29512 | A11 font (NotoSansChakma-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCham-Bold.ttf | file | 22272 | A11 font (NotoSansCham-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCham-Regular.ttf | file | 22264 | A11 font (NotoSansCham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCherokee-Regular.ttf | file | 58168 | A11 font (NotoSansCherokee-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCoptic-Regular.ttf | file | 21984 | A11 font (NotoSansCoptic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCuneiform-Regular.ttf | file | 500380 | A11 font (NotoSansCuneiform-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansCypriot-Regular.ttf | file | 7980 | A11 font (NotoSansCypriot-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDeseret-Regular.ttf | file | 10512 | A11 font (NotoSansDeseret-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Bold.otf | file | 118560 | A11 font (NotoSansDevanagari-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Medium.otf | file | 122896 | A11 font (NotoSansDevanagari-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagari-Regular.otf | file | 115204 | A11 font (NotoSansDevanagari-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Bold.otf | file | 108636 | A11 font (NotoSansDevanagariUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Medium.otf | file | 111972 | A11 font (NotoSansDevanagariUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansDevanagariUI-Regular.otf | file | 105368 | A11 font (NotoSansDevanagariUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEgyptianHieroglyphs-Regular.ttf | file | 505436 | A11 font (NotoSansEgyptianHieroglyphs-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansElbasan-Regular.otf | file | 8788 | A11 font (NotoSansElbasan-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEthiopic-Bold.ttf | file | 143364 | A11 font (NotoSansEthiopic-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansEthiopic-Regular.ttf | file | 143228 | A11 font (NotoSansEthiopic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGeorgian-VF.ttf | file | 66720 | A11 font (NotoSansGeorgian-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGlagolitic-Regular.ttf | file | 15676 | A11 font (NotoSansGlagolitic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGothic-Regular.ttf | file | 6032 | A11 font (NotoSansGothic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujarati-Bold.ttf | file | 117020 | A11 font (NotoSansGujarati-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujarati-Regular.ttf | file | 120040 | A11 font (NotoSansGujarati-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujaratiUI-Bold.ttf | file | 114312 | A11 font (NotoSansGujaratiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGujaratiUI-Regular.ttf | file | 117380 | A11 font (NotoSansGujaratiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGunjalaGondi-Regular.otf | file | 32336 | A11 font (NotoSansGunjalaGondi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhi-Bold.ttf | file | 31620 | A11 font (NotoSansGurmukhi-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhi-Regular.ttf | file | 31780 | A11 font (NotoSansGurmukhi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhiUI-Bold.ttf | file | 32380 | A11 font (NotoSansGurmukhiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansGurmukhiUI-Regular.ttf | file | 32132 | A11 font (NotoSansGurmukhiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHanifiRohingya-Regular.otf | file | 13432 | A11 font (NotoSansHanifiRohingya-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHanunoo-Regular.ttf | file | 6768 | A11 font (NotoSansHanunoo-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHatran-Regular.otf | file | 4388 | A11 font (NotoSansHatran-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHebrew-Bold.ttf | file | 17540 | A11 font (NotoSansHebrew-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansHebrew-Regular.ttf | file | 17352 | A11 font (NotoSansHebrew-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansImperialAramaic-Regular.ttf | file | 5632 | A11 font (NotoSansImperialAramaic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansInscriptionalPahlavi-Regular.ttf | file | 5668 | A11 font (NotoSansInscriptionalPahlavi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansInscriptionalParthian-Regular.ttf | file | 7508 | A11 font (NotoSansInscriptionalParthian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansJavanese-Regular.otf | file | 86944 | A11 font (NotoSansJavanese-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKaithi-Regular.ttf | file | 59452 | A11 font (NotoSansKaithi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannada-Bold.ttf | file | 80852 | A11 font (NotoSansKannada-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannada-Regular.ttf | file | 82152 | A11 font (NotoSansKannada-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannadaUI-Bold.ttf | file | 79584 | A11 font (NotoSansKannadaUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKannadaUI-Regular.ttf | file | 81092 | A11 font (NotoSansKannadaUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKayahLi-Regular.ttf | file | 8024 | A11 font (NotoSansKayahLi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKharoshthi-Regular.ttf | file | 21860 | A11 font (NotoSansKharoshthi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmer-VF.ttf | file | 143484 | A11 font (NotoSansKhmer-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmerUI-Bold.ttf | file | 36216 | A11 font (NotoSansKhmerUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhmerUI-Regular.ttf | file | 37932 | A11 font (NotoSansKhmerUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansKhojki-Regular.otf | file | 26928 | A11 font (NotoSansKhojki-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLao-Bold.ttf | file | 29176 | A11 font (NotoSansLao-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLao-Regular.ttf | file | 30564 | A11 font (NotoSansLao-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLaoUI-Bold.ttf | file | 29228 | A11 font (NotoSansLaoUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLaoUI-Regular.ttf | file | 30568 | A11 font (NotoSansLaoUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLepcha-Regular.ttf | file | 102060 | A11 font (NotoSansLepcha-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLimbu-Regular.ttf | file | 11100 | A11 font (NotoSansLimbu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLinearA-Regular.otf | file | 33916 | A11 font (NotoSansLinearA-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLinearB-Regular.ttf | file | 57936 | A11 font (NotoSansLinearB-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLisu-Regular.ttf | file | 5676 | A11 font (NotoSansLisu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLycian-Regular.ttf | file | 4308 | A11 font (NotoSansLycian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansLydian-Regular.ttf | file | 4268 | A11 font (NotoSansLydian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Bold.otf | file | 47976 | A11 font (NotoSansMalayalam-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Medium.otf | file | 53468 | A11 font (NotoSansMalayalam-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalam-Regular.otf | file | 48048 | A11 font (NotoSansMalayalam-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Bold.otf | file | 47908 | A11 font (NotoSansMalayalamUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Medium.otf | file | 53408 | A11 font (NotoSansMalayalamUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMalayalamUI-Regular.otf | file | 47972 | A11 font (NotoSansMalayalamUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMandaic-Regular.ttf | file | 15328 | A11 font (NotoSansMandaic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansManichaean-Regular.otf | file | 16608 | A11 font (NotoSansManichaean-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMarchen-Regular.otf | file | 63992 | A11 font (NotoSansMarchen-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMasaramGondi-Regular.otf | file | 23016 | A11 font (NotoSansMasaramGondi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMeeteiMayek-Regular.ttf | file | 13940 | A11 font (NotoSansMeeteiMayek-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMeroitic-Regular.otf | file | 20064 | A11 font (NotoSansMeroitic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMiao-Regular.otf | file | 22908 | A11 font (NotoSansMiao-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMongolian-Regular.ttf | file | 113656 | A11 font (NotoSansMongolian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMro-Regular.otf | file | 5680 | A11 font (NotoSansMro-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMultani-Regular.otf | file | 7808 | A11 font (NotoSansMultani-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Bold.otf | file | 110508 | A11 font (NotoSansMyanmar-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Medium.otf | file | 115600 | A11 font (NotoSansMyanmar-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmar-Regular.otf | file | 110380 | A11 font (NotoSansMyanmar-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Bold.otf | file | 112636 | A11 font (NotoSansMyanmarUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Medium.otf | file | 117084 | A11 font (NotoSansMyanmarUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansMyanmarUI-Regular.otf | file | 112332 | A11 font (NotoSansMyanmarUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNKo-Regular.ttf | file | 18716 | A11 font (NotoSansNKo-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNabataean-Regular.otf | file | 6624 | A11 font (NotoSansNabataean-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNewTaiLue-Regular.ttf | file | 14908 | A11 font (NotoSansNewTaiLue-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansNewa-Regular.otf | file | 66132 | A11 font (NotoSansNewa-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOgham-Regular.ttf | file | 4464 | A11 font (NotoSansOgham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOlChiki-Regular.ttf | file | 7628 | A11 font (NotoSansOlChiki-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldItalic-Regular.ttf | file | 5000 | A11 font (NotoSansOldItalic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldNorthArabian-Regular.otf | file | 6276 | A11 font (NotoSansOldNorthArabian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldPermic-Regular.otf | file | 8628 | A11 font (NotoSansOldPermic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldPersian-Regular.ttf | file | 12420 | A11 font (NotoSansOldPersian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldSouthArabian-Regular.ttf | file | 4724 | A11 font (NotoSansOldSouthArabian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOldTurkic-Regular.ttf | file | 7856 | A11 font (NotoSansOldTurkic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriya-Bold.ttf | file | 84624 | A11 font (NotoSansOriya-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriya-Regular.ttf | file | 85224 | A11 font (NotoSansOriya-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriyaUI-Bold.ttf | file | 80180 | A11 font (NotoSansOriyaUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOriyaUI-Regular.ttf | file | 80728 | A11 font (NotoSansOriyaUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOsage-Regular.ttf | file | 10556 | A11 font (NotoSansOsage-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansOsmanya-Regular.ttf | file | 7472 | A11 font (NotoSansOsmanya-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPahawhHmong-Regular.otf | file | 13228 | A11 font (NotoSansPahawhHmong-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPalmyrene-Regular.otf | file | 8604 | A11 font (NotoSansPalmyrene-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPauCinHau-Regular.otf | file | 8204 | A11 font (NotoSansPauCinHau-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPhagsPa-Regular.ttf | file | 28404 | A11 font (NotoSansPhagsPa-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansPhoenician-Regular.ttf | file | 5404 | A11 font (NotoSansPhoenician-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansRejang-Regular.ttf | file | 6476 | A11 font (NotoSansRejang-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansRunic-Regular.ttf | file | 8528 | A11 font (NotoSansRunic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSamaritan-Regular.ttf | file | 9772 | A11 font (NotoSansSamaritan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSaurashtra-Regular.ttf | file | 18720 | A11 font (NotoSansSaurashtra-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSharada-Regular.otf | file | 27752 | A11 font (NotoSansSharada-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansShavian-Regular.ttf | file | 6020 | A11 font (NotoSansShavian-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Bold.otf | file | 84432 | A11 font (NotoSansSinhala-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Medium.otf | file | 90904 | A11 font (NotoSansSinhala-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhala-Regular.otf | file | 84072 | A11 font (NotoSansSinhala-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Bold.otf | file | 84464 | A11 font (NotoSansSinhalaUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Medium.otf | file | 90932 | A11 font (NotoSansSinhalaUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSinhalaUI-Regular.otf | file | 84100 | A11 font (NotoSansSinhalaUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSoraSompeng-Regular.otf | file | 6388 | A11 font (NotoSansSoraSompeng-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSundanese-Regular.ttf | file | 10356 | A11 font (NotoSansSundanese-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSylotiNagri-Regular.ttf | file | 14904 | A11 font (NotoSansSylotiNagri-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSymbols-Regular-Subsetted.ttf | file | 709192 | A11 font (NotoSansSymbols-Regular-Subsetted.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSymbols-Regular-Subsetted2.ttf | file | 32932 | A11 font (NotoSansSymbols-Regular-Subsetted2.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacEastern-Regular.ttf | file | 50164 | A11 font (NotoSansSyriacEastern-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacEstrangela-Regular.ttf | file | 46396 | A11 font (NotoSansSyriacEstrangela-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansSyriacWestern-Regular.ttf | file | 52380 | A11 font (NotoSansSyriacWestern-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTagalog-Regular.ttf | file | 5640 | A11 font (NotoSansTagalog-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTagbanwa-Regular.ttf | file | 5596 | A11 font (NotoSansTagbanwa-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiLe-Regular.ttf | file | 10012 | A11 font (NotoSansTaiLe-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiTham-Regular.ttf | file | 48064 | A11 font (NotoSansTaiTham-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTaiViet-Regular.ttf | file | 15852 | A11 font (NotoSansTaiViet-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Bold.otf | file | 30896 | A11 font (NotoSansTamil-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Medium.otf | file | 32972 | A11 font (NotoSansTamil-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamil-Regular.otf | file | 30864 | A11 font (NotoSansTamil-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Bold.otf | file | 30980 | A11 font (NotoSansTamilUI-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Medium.otf | file | 33016 | A11 font (NotoSansTamilUI-Medium.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTamilUI-Regular.otf | file | 30908 | A11 font (NotoSansTamilUI-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTelugu-Bold.ttf | file | 110460 | A11 font (NotoSansTelugu-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTelugu-Regular.ttf | file | 110700 | A11 font (NotoSansTelugu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTeluguUI-Bold.ttf | file | 111716 | A11 font (NotoSansTeluguUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTeluguUI-Regular.ttf | file | 111976 | A11 font (NotoSansTeluguUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaana-Bold.ttf | file | 14504 | A11 font (NotoSansThaana-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaana-Regular.ttf | file | 14412 | A11 font (NotoSansThaana-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThai-Bold.ttf | file | 18336 | A11 font (NotoSansThai-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThai-Regular.ttf | file | 21380 | A11 font (NotoSansThai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaiUI-Bold.ttf | file | 19000 | A11 font (NotoSansThaiUI-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansThaiUI-Regular.ttf | file | 22024 | A11 font (NotoSansThaiUI-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTibetan-Bold.ttf | file | 373120 | A11 font (NotoSansTibetan-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTibetan-Regular.ttf | file | 401764 | A11 font (NotoSansTibetan-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansTifinagh-Regular.otf | file | 24924 | A11 font (NotoSansTifinagh-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansUgaritic-Regular.ttf | file | 6772 | A11 font (NotoSansUgaritic-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansVai-Regular.ttf | file | 64292 | A11 font (NotoSansVai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansWancho-Regular.otf | file | 14216 | A11 font (NotoSansWancho-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansWarangCiti-Regular.otf | file | 20532 | A11 font (NotoSansWarangCiti-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSansYi-Regular.ttf | file | 122904 | A11 font (NotoSansYi-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Bold.ttf | file | 247892 | A11 font (NotoSerif-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-BoldItalic.ttf | file | 263080 | A11 font (NotoSerif-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Italic.ttf | file | 249748 | A11 font (NotoSerif-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerif-Regular.ttf | file | 246740 | A11 font (NotoSerif-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifArmenian-Bold.otf | file | 12212 | A11 font (NotoSerifArmenian-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifArmenian-Regular.otf | file | 13628 | A11 font (NotoSerifArmenian-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifBengali-Bold.ttf | file | 117136 | A11 font (NotoSerifBengali-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifBengali-Regular.ttf | file | 118356 | A11 font (NotoSerifBengali-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifCJK-Regular.ttc | file | 24776440 | A11 font (NotoSerifCJK-Regular.ttc) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifDevanagari-Bold.ttf | file | 79112 | A11 font (NotoSerifDevanagari-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifDevanagari-Regular.ttf | file | 78420 | A11 font (NotoSerifDevanagari-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifEthiopic-Bold.otf | file | 128612 | A11 font (NotoSerifEthiopic-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifEthiopic-Regular.otf | file | 112600 | A11 font (NotoSerifEthiopic-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGeorgian-VF.ttf | file | 80416 | A11 font (NotoSerifGeorgian-VF.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGujarati-Bold.ttf | file | 63944 | A11 font (NotoSerifGujarati-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGujarati-Regular.ttf | file | 65156 | A11 font (NotoSerifGujarati-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGurmukhi-Bold.otf | file | 29564 | A11 font (NotoSerifGurmukhi-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifGurmukhi-Regular.otf | file | 27584 | A11 font (NotoSerifGurmukhi-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifHebrew-Bold.ttf | file | 17208 | A11 font (NotoSerifHebrew-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifHebrew-Regular.ttf | file | 17120 | A11 font (NotoSerifHebrew-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKannada-Bold.ttf | file | 90792 | A11 font (NotoSerifKannada-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKannada-Regular.ttf | file | 92644 | A11 font (NotoSerifKannada-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKhmer-Bold.otf | file | 48076 | A11 font (NotoSerifKhmer-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifKhmer-Regular.otf | file | 40688 | A11 font (NotoSerifKhmer-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifLao-Bold.ttf | file | 30164 | A11 font (NotoSerifLao-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifLao-Regular.ttf | file | 30632 | A11 font (NotoSerifLao-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMalayalam-Bold.ttf | file | 49964 | A11 font (NotoSerifMalayalam-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMalayalam-Regular.ttf | file | 49636 | A11 font (NotoSerifMalayalam-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMyanmar-Bold.otf | file | 136260 | A11 font (NotoSerifMyanmar-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifMyanmar-Regular.otf | file | 137544 | A11 font (NotoSerifMyanmar-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifSinhala-Bold.otf | file | 85456 | A11 font (NotoSerifSinhala-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifSinhala-Regular.otf | file | 74676 | A11 font (NotoSerifSinhala-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTamil-Bold.otf | file | 31752 | A11 font (NotoSerifTamil-Bold.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTamil-Regular.otf | file | 31016 | A11 font (NotoSerifTamil-Regular.otf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTelugu-Bold.ttf | file | 150100 | A11 font (NotoSerifTelugu-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifTelugu-Regular.ttf | file | 151200 | A11 font (NotoSerifTelugu-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifThai-Bold.ttf | file | 18648 | A11 font (NotoSerifThai-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/NotoSerifThai-Regular.ttf | file | 19300 | A11 font (NotoSerifThai-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Black.ttf | file | 306428 | A11 font (Roboto-Black.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-BlackItalic.ttf | file | 330448 | A11 font (Roboto-BlackItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Bold.ttf | file | 306940 | A11 font (Roboto-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-BoldItalic.ttf | file | 332160 | A11 font (Roboto-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Italic.ttf | file | 328640 | A11 font (Roboto-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Light.ttf | file | 307192 | A11 font (Roboto-Light.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-LightItalic.ttf | file | 332172 | A11 font (Roboto-LightItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Medium.ttf | file | 306536 | A11 font (Roboto-Medium.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-MediumItalic.ttf | file | 330796 | A11 font (Roboto-MediumItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Regular.ttf | file | 305608 | A11 font (Roboto-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-Thin.ttf | file | 307664 | A11 font (Roboto-Thin.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/Roboto-ThinItalic.ttf | file | 329700 | A11 font (Roboto-ThinItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Bold.ttf | file | 303944 | A11 font (RobotoCondensed-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-BoldItalic.ttf | file | 330504 | A11 font (RobotoCondensed-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Italic.ttf | file | 329372 | A11 font (RobotoCondensed-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Light.ttf | file | 302300 | A11 font (RobotoCondensed-Light.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-LightItalic.ttf | file | 332504 | A11 font (RobotoCondensed-LightItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Medium.ttf | file | 303604 | A11 font (RobotoCondensed-Medium.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-MediumItalic.ttf | file | 330348 | A11 font (RobotoCondensed-MediumItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/RobotoCondensed-Regular.ttf | file | 300664 | A11 font (RobotoCondensed-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Bold.ttf | file | 290916 | A11 font (SourceSansPro-Bold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-BoldItalic.ttf | file | 103200 | A11 font (SourceSansPro-BoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Italic.ttf | file | 103828 | A11 font (SourceSansPro-Italic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-Regular.ttf | file | 293516 | A11 font (SourceSansPro-Regular.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-SemiBold.ttf | file | 291864 | A11 font (SourceSansPro-SemiBold.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/fonts/SourceSansPro-SemiBoldItalic.ttf | file | 103556 | A11 font (SourceSansPro-SemiBoldItalic.ttf) | Android font manager | 4.3 fonts; A11-specific | A11-CORE |  |
| root/framework/framework-res.apk | apk | 41872128 | A11 framework/resource (framework-res.apk) | Android resources/framework | 4.3 framework-res.apk/org.lineageos; replace | A11-CORE |  |
| root/framework/org.lineageos.platform-res.apk | apk | 411490 | A11 framework/resource (org.lineageos.platform-res.apk) | Android resources/framework | 4.3 framework-res.apk/org.lineageos; replace | A11-CORE |  |
| root/i18n/etc/icu/icudt66l.dat | file | 25160416 | A11 ICU/i18n data (icudt66l.dat) | Android ICU | 4.3 usr/icu; A11-specific | A11-CORE |  |
| root/priv-app/ExternalStorageProvider/ExternalStorageProvider.apk | apk | 61854 | A11 privileged app (ExternalStorageProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/ExtServices/ExtServices.apk | apk | 8538 | A11 privileged app (ExtServices.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/LineageSettingsProvider/LineageSettingsProvider.apk | apk | 1175259 | A11 privileged app (LineageSettingsProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/MediaProviderLegacy/MediaProviderLegacy.apk | apk | 1595877 | A11 privileged app (MediaProviderLegacy.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/NetworkPermissionConfig/NetworkPermissionConfig.apk | apk | 16798 | A11 privileged app (NetworkPermissionConfig.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/PackageInstaller/PackageInstaller.apk | apk | 3103044 | A11 privileged app (PackageInstaller.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/PermissionController/PermissionController.apk | apk | 8752370 | A11 privileged app (PermissionController.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/SettingsProvider/SettingsProvider.apk | apk | 1388702 | A11 privileged app (SettingsProvider.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/priv-app/Shell/Shell.apk | apk | 420300 | A11 privileged app (Shell.apk) | Android PM/permissions; QNX player data | 4.3 priv-app/system app; A11 required | A11-CORE |  |
| root/system_ext/etc/permissions/com.android.launcher3.xml | file | 1083 | A11 system_ext (com.android.launcher3.xml) | Android system extension | 4.3 system_ext absent; A11-specific | A11-CORE |  |
| root/system_ext/etc/permissions/com.android.systemui.xml | file | 4434 | A11 system_ext (com.android.systemui.xml) | Android system extension | 4.3 system_ext absent; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/telephonylookup.xml | file | 248 | A11 timezone data (telephonylookup.xml) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tz_version | file | 17 | A11 timezone data (tz_version) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tzdata | file | 471223 | A11 timezone data (tzdata) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |
| root/tzdata/etc/tz/tzlookup.xml | file | 32176 | A11 timezone data (tzlookup.xml) | Android tzdata | 4.3 usr/share/zoneinfo; A11-specific | A11-CORE |  |


---

# Appendix E - A11 integration/deployment scripts

| Script | Bytes | Role | Mapping | Disposition |
|---|---|---|---|---|
| player_apps/a11_player_start.sh | 2596 | A11 integration script (player_apps/a11_player_start.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_apps/a11_registrar.sh | 3909 | A11 integration script (player_apps/a11_registrar.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_apps/a11_sync_cards.sh | 2693 | A11 integration script (player_apps/a11_sync_cards.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_apps/finish_player_hook.sh | 1147 | A11 integration script (player_apps/finish_player_hook.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| player_apps/install_player_apps.sh | 3956 | A11 integration script (player_apps/install_player_apps.sh) | A11 validation/deployment helper | A11-SUPPORT |
| player_apps/rewrite_hook.sh | 1001 | A11 integration script (player_apps/rewrite_hook.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| player_apps/run_zygote.sh | 2247 | A11 integration script (player_apps/run_zygote.sh) | A11 env/zygote; devuser/on-demand; A11-CORE | A11-CORE |
| inplace/a11_init_player.sh | 2500 | A11 integration script (inplace/a11_init_player.sh) | A11 validation/deployment helper | A11-SUPPORT |
| inplace/add_pathtrust.sh | 495 | A11 integration script (inplace/add_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/check_pathtrust.sh | 439 | A11 integration script (inplace/check_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/fix_a11_init.sh | 684 | A11 integration script (inplace/fix_a11_init.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/install_pathtrust_addon.sh | 867 | A11 integration script (inplace/install_pathtrust_addon.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/map_a11_player.sh | 9865 | A11 integration script (inplace/map_a11_player.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/mark_a11_tree.sh | 665 | A11 integration script (inplace/mark_a11_tree.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/mark_check_pathtrust.sh | 300 | A11 integration script (inplace/mark_check_pathtrust.sh) | pathtrust marks for modified player binaries; only for in-place experiment | A11-SUPPORT |
| inplace/restore_player_libs.sh | 2884 | A11 integration script (inplace/restore_player_libs.sh) | in-place mapping/recovery experiment; not final | A11-LEGACY |
| inplace/show_a11_log.sh | 362 | A11 integration script (inplace/show_a11_log.sh) | A11 validation/deployment helper | A11-SUPPORT |
| player_legacy/a11_player_start.sh | 3235 | A11 integration script (player_legacy/a11_player_start.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_legacy/a11_registrar.sh | 3911 | A11 integration script (player_legacy/a11_registrar.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_legacy/a11_sync_cards.sh | 2695 | A11 integration script (player_legacy/a11_sync_cards.sh) | stock installer/Apk2Bar + card staging; A11-INTEG | A11-INTEG |
| player_legacy/install_player_hook.sh | 3889 | A11 integration script (player_legacy/install_player_hook.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| player_legacy/uninstall_player_hook.sh | 543 | A11 integration script (player_legacy/uninstall_player_hook.sh) | in-place player wrapper experiment; do not use final | A11-LEGACY |
| art/control_relay.sh | 2663 | A11 root/relay script (control_relay.sh) | correct parallel/on-demand architecture; root relay -> devuser A11 | A11-CORE |
| art/a11_on_demand.sh | 1689 | A11 root/relay script (a11_on_demand.sh) | correct parallel/on-demand architecture; root relay -> devuser A11 | A11-CORE |
| art/a11_boot.sh | 769 | A11 root/relay script (a11_boot.sh) | devuser headless boot; validation only | A11-OPT |
| art/a11_incoming.sh | 726 | A11 root/relay script (a11_incoming.sh) | validation/restore helper | A11-SUPPORT |
| art/a11_restore_43.sh | 765 | A11 root/relay script (a11_restore_43.sh) | validation/restore helper | A11-SUPPORT |
| art/a11boot_start.sh | 1241 | A11 root/relay script (a11boot_start.sh) | AutoRoot /var/addons addon; optional/legacy; not final stock-card path | A11-OPT |
| art/a11_boot_hook_install.sh | 1291 | A11 root/relay script (a11_boot_hook_install.sh) | validation/restore helper | A11-SUPPORT |
| art/a11_boot_hook_uninstall.sh | 481 | A11 root/relay script (a11_boot_hook_uninstall.sh) | validation/restore helper | A11-SUPPORT |
| art/install_navigatorshell_shim.sh | 897 | A11 root/relay script (install_navigatorshell_shim.sh) | validation/restore helper | A11-SUPPORT |
| art/restore_navigatorshell.sh | 422 | A11 root/relay script (restore_navigatorshell.sh) | validation/restore helper | A11-SUPPORT |
