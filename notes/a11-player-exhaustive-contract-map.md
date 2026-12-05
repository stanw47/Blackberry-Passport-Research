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
