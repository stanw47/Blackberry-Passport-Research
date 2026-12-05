# BB10 Android runtime — full map (v1)

Generated 2026-10-30 from the retail Passport dump (`recon/passport-runtime-4.3/`)
plus live device evidence. Companion data files live in `recon/player-map/`.

This document is the index to the machine-generated maps; every number below is
reproducible with the scripts in `tools/player-map/`.

---

## 0. TL;DR

- The runtime is **1,172 files**, **1,172 of them md5-exact** against the
  1,179-entry dump manifest. Nothing is absent; **7 audio files differ** in
  content (case-variant `.ogg` duplicates captured twice with different hashes).
- Native layer: **241 ELF32** binaries/libraries, **87,269 exported symbols**,
  **989 symbols with no Android provider** (the QNX boundary), **40 QNX
  libraries** referenced but not shipped.
- Java layer: **20,995 classes**, **227,790 methods**, **111,314 fields** parsed
  from the 94 odex/jar/dex sources, with no per-source cap.
- The runtime is **AOSP 4.3 recompiled against QNX libc/libcpp** — not a bionic
  container. Every Android binary links `libc.so.3`, `libcpp-ne.so.4`,
  `libbionic.so`, `libslog2.so.1`.
- **APKs are installed by the Android runtime, not by BB10's installer.**
  BB10's installer rejects a raw APK (`result::failure 500 'Package-Id'`).
  RIM's patched framework (`com.qnx.internal.installer`, incl. **`Apk2Bar`**)
  registers each installed APK with BB10 over PPS, which is what creates the
  app-drawer entry.

---

## 1. How this map was produced (reproducible)

| script | output |
|---|---|
| `tools/player-map/map_player.py` | `elf-deps.tsv`, `undefined-boundary.tsv`, `REPORT.md` |
| `tools/player-map/map_deep.py` | `inventory.tsv`, `java-classes.tsv`, `java-methods.tsv.gz`, `strings-surface.tsv`, `apk-packages.tsv` |
| `tools/player-map/map_fix.py` | `strings-surface.tsv` (broad), `external-surface.md` |
| `tools/player-map/apk_axml.py` | `apk-packages.tsv` (binary-XML manifest parser) |

Environment: ARM GNU `readelf`, Python 3.11 (stdlib only), dump extracted from
the three tars in `recon/passport-runtime-4.3/`.

---

## 2. Completeness (`recon/player-map/completeness.md`)

```
manifest entries:            1179
present + md5 exact:         1172
absent:                         0
present but different:          7   (case-variant .ogg audio, harmless)
```

Extraction totals: 1,172 files across three tars
(`player43` 1,091; `var_android` 5; `appdata_android` 76).

---

## 3. Inventory (`inventory.tsv`, 1,172 rows: path, size, sha256, kind)

| kind | count | notes |
|---|---|---|
| other | 605 | media, fonts, db, config, binaries without ELF magic |
| db | 34 | SQLite (browser, contacts, accounts…) |
| xml | 43 | config/permissions |
| png | 61 | assets/icons |
| **elf** | **241** | executables + shared libs |
| **apk** | **65** | preinstalled Android apps |
| **odex** | **94** | optimised dex (framework + apps) |
| **jar** | **29** | boot classpath + libs |
| rcfs | 2 | compressed read-only images |

Container identity (`native/system/build.cfg`):
`sdk=18`, `release=4.3`, `id=10.3.3.213`, `player-2.0.0_dev.eng.SER`,
built 2016-04-25 by `ec_agent`, `abi=armeabi-v7a`, `tags=release-keys`.

---

## 4. Layout & lifecycle

```
/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns
├── META-INF/            MANIFEST.MF (+ SF/EC)
├── public/              icon, splash
└── native/
    ├── init.cfg         AOSP 4.3 init.rc (710 lines, kernel bits commented out)
    ├── blackberry-tablet.xml   the BB10 contract (2 actions, 288 assets)
    ├── default.cfg      ro.secure=1, ro.debuggable=0, persist.sys.usb.config=none
    ├── version.txt      version:sys.android=10.3.3.213
    ├── sbin/            adbd, android_launcher
    ├── scripts/         19 shell scripts (launch/restart/kill/log)
    ├── images/          splash, virtual keys, bucket_*
    └── system/          the AOSP 4.3 userland
        ├── bin 68   lib 181   app 129   etc 236   framework 59
        ├── fonts 54 media 207 usr 40 tts 12 xbin 2 native 6
```

Descriptor (exact, `descriptor-actions.md`):

```xml
<action>access_shared,android_player</action>
<action system="true">_sys_use_consumer_push,run_native,permanent,hidden</action>
```

Start order (`scripts/start-android-core.sh`, run inside the player):
`lowmemorykiller` → `android_resmgr` (provides `/data`) → `epolld` →
`logd` → **`binder`** → `shrimp`, then `/system/bin/init android_core`
starts the 12 init.cfg services (`init-services.md`): console, adbd,
**servicemanager**, **zygote**, drm, media, bootanim, installd, keystore,
dumpstate, flashlog, dumplog.

Notable: **SurfaceFlinger is started by system_server**, not init
(`setprop system_init.startsurfaceflinger 1`; the service block is commented out).

Supervisor: `restart-android-core.sh` checks `binder`, `init`,
`lowmemorykiller` via `pidin` and restarts the core if any is missing.

---

## 5. Native layer (241 ELFs)

Dependency reality (`elf-deps.tsv`):

| dependency | needed by |
|---|---|
| `libc.so.3` (QNX libc) | 234 |
| `libbionic.so` (RIM Android-compat layer) | 238 |
| `libcpp-ne.so.4` (QNX C++ runtime) | 233 |
| `libslog2.so.1` (QNX logging) | 234 |
| `libm.so.2` / `libm_android.so` | 233 / — |

**40 QNX libraries are referenced but absent** from the container (resolved by
the OS): `libsocket.so.3`, `libpps.so.1`, `libscreen.so.1`, `libnbutil.so.1`,
`libimg.so.1`, `libaudio_manager.so.1`, `libasound.so.2`, `libcamapi.so.1`,
`libcsm.so.1`, `liblocation_manager.so.1`, `libmmrndclient.so.1`,
`libbtapi.so.1`, `libforensics.so.1`, `libinput_client.so.1`,
`libinput_utilities.so.1`, `libclipboard.so.1`, `libtrackpad_converter.so.1`,
`libbb_a11y_*.so.1`, `libresarb.so.1`, `libsensor.so.1`, `libPushService.so.1`,
`libstrm.so.1`, `libcontext.so.1`, `libnfc.so.1`, `libtracelog.so.1`,
`libbacktrace.so.1`, `libexpat.so.2`, `libfreetype.so.1`, `libz.so.2`,
`libsqlite3.so.1`, `libxml2.so.1`, `libxslt.so.2`, `libexif.so.1`.

**989 boundary symbols** (`undefined-boundary.tsv`) are provided by QNX, not by
any Android library — the true shim surface. Dominant groups: file/syscalls
(`open/read/write/ioctl/devctl`), `mmap*`, pthread, `slog2*`, QNX messaging
(`MsgSend*`, `MsgReply`, `MsgDeliverEvent`), resmgr (`resmgr_msgread`,
`resmgr_attach` users), and `FT_*` (QNX freetype).

Heaviest importers: `libandroid_runtime.so` (1,838 undefined), `libwebcore.so`
(1,101), `libjavacore.so` (752), `libmediaplayerservice.so` (674),
`libicui18n_android.so` (606), `libstagefright.so` (506),
`libcameraservice.so` (487), `libsurfaceflinger.so` (423).

### 5.1 The non-Android side (verified on device)

All 36 QNX libraries the runtime links against exist on the phone
(`/proc/boot`, `/lib`, `/usr/lib`), e.g.:

```
libc.so.3           598,616  /proc/boot
libm.so.2           142,953  /proc/boot
libcpp-ne.so.4      290,420  /lib
libslog2.so.1        33,130  /proc/boot
libpps.so.1          29,392  /proc/boot
libscreen.so.1       71,588  /usr/lib
libcamapi.so.1      158,640  /usr/lib
libasound.so.2      227,208  /lib
libaudio_manager.so.1 63,732 /usr/lib
libbtapi.so.1       122,260  /usr/lib
liblocation_manager.so.1 21,896 /usr/lib
libinput_utilities.so.1 996,700 /lib
libsqlite3.so.1     481,536  /usr/lib
libxml2.so.1        720,940  /usr/lib
libfreetype.so.1    362,728  /usr/lib
```

(Full list + sizes in `/accounts/devuser/qnxside.txt` capture; see §11 for the
PPS surface.)

### 5.2 Call graph

`callgraph.tsv.gz` — **237 ELFs disassembled**, **336,497 call edges**, plus
`callgraph-large.tsv` for the four binaries > 2 MB:

| binary | edges |
|---|---|
| `libLLVM.so` | 152,624 |
| `libwebcore.so` | 211,612 |
| `libchromium_net.so` | 56,691 |
| `libskia.so` | 29,698 |
| **large total** | **450,625** |

**Grand total: 787,122 call edges across all 241 ELFs** (no skips).

Top callees overall (`callgraph-hubs.md` + large run):

```
__stack_chk_fail@plt        41,601
__android_log_print@plt      7,758
operator delete             13,336
operator new                 7,134
memcpy                       9,885
__get_errno_ptr              2,528
systemTime                   2,238
RefBase::incStrong           1,975
```

---

### 5.3 The two runtime daemons

**`android_resmgr`** (39,408 B) — the `/data` and device-node provider. It imports
the full QNX resmgr API (`dispatch_create`, `resmgr_attach`, `resmgr_msgread`,
`resmgr_ocb`, `thread_pool_create/start`, `iofunc_*`, `devctl`) plus
`pps_decoder_*`. It serves:

```
/dev/alarm
/dev/android/{data,eventfd,extsd,sd,system}
/dev/zero
```

and backs the Linux-isms Android expects:

```
/proc/{cpuinfo,meminfo,mounts,stat,version,net/{arp,dev,route,tcp,tcp6,udp,udp6}}
/system/cpu/{online,possible,present}
/system/cpu/cpu{0,1}/cpufreq/{cpuinfo_max_freq,stats/time_in_state}
```

Bound paths: `/accounts/1000/appdata/sys.android….ns/data/apdata`,
`/accounts/1000/removable/sdcard`, `/accounts/1000/shared/misc/android`.
PPS: `/pps/services/carriermanager/config_status`.

**`shrimp`** (71,808 B) — no resmgr; pure PPS client/server using
`pps_encoder_*`/`pps_decoder_*` and `procmgr_ability`. It owns
`/pps/services/android` and `/pps/services/android/shrimp`, polls
`/pps/system/navigator/control`, and keeps state in
`/system/qnx/shrimp.pid` + `shrimp.sqlite`. Embedded source paths name its
modules: `appmanager.cpp`, `navigatorpolltask.cpp`, `pollmanager.cpp`,
`pushclient.cpp`, `shrimppolltask.cpp`, `main.cpp`.

Full inventory: `recon/player-map/resmgr-shrimp.md`.

### 5.4 Indirect calls and vtables

`indirect-calls.tsv.gz` — resolved dispatch targets from relocations:

```
ELF binaries scanned:              241
relocated pointer tables:        3,964
table entries resolved:         95,388   (648 are named C++ vtables)
register-indirect call sites:   13,460   (blx/bx reg — not statically resolvable)
```

Example row (`app_process`):

```
_ZTVN7android10AppRuntimeE   entry 0..5 -> AppRuntime virtual methods
```

Heaviest dispatch: `libwebcore.so` 2,645 tables / 84,197 entries,
`libchromium_net.so` 352 / 2,126, `libEGL.so` 7 / 1,654, `libLLVM.so` 209 /
1,265; most `blx` sites are in `libdvm.so` (1,093).

## 6. HAL modules (`hal-contracts.md`)

| module | QNX service behind it |
|---|---|
| `audio.primary`, `audio_policy` | `libasound.so.2`, `libaudio_manager.so.1` |
| `camera` | `libcamapi.so.1`, `libcsm.so.1`, PPS, `libhwplatform` |
| `gps` | `liblocation_manager.so.1`, PPS |
| `bluetooth` | `libbtapi.so.1`, PPS, `libforensics` |
| `sensors` | PPS |
| `gralloc.Adreno` | `libscreen.so.1`, `libgralloc_screen`, `libimg`, `libhwplatform`, `libGLESv1_CM` |
| `gralloc.SGX` / `gralloc.default` | `libscreen.so.1`, `libframebuffer_screen` |
| `hwcomposer` | `libhwcwindow`, `libframebuffer_screen`, `libEGL` |
| `keystore` | `libkeystore_binder`, `libcrypto` |
| `power`, `local_time` | none (pure) |

---

## 7. Java layer (`java-classes.tsv`, `java-methods.tsv.gz`)

- **20,995 classes**, **227,790 methods** (with full descriptors), **111,314 fields**
  — extracted with **no per-source cap** (`java-classes-full.tsv`,
  `java-methods-full.tsv.gz`, `java-fields-full.tsv.gz`).
- Largest sources: `framework.odex` 5,792 classes · `core.odex` 2,326 ·
  `Gallery2.odex` 1,778 · `services.odex` 1,223 · `Contacts.odex` 1,053 ·
  `ext.odex` 1,008 · `Settings.odex` 974 · `bouncycastle.odex` 802.
- 65 preinstalled APKs, package ids parsed from binary `AndroidManifest.xml`
  (`apk-packages.tsv`), e.g. `com.android.browser`, `com.android.contacts`,
  `com.android.calculator2`, `com.rim.inputmethod`.

RIM-specific Java surface found in the framework (this is the interesting part):

```
com.qnx.internal.installer.{
  Apk2Bar, AndroidManifest, AndroidResourceParser,
  IQNXInstallerService, IQNXInstallerServiceInstallObserver,
  IQNXInstallerServicePermissionObserver, PrivilegedApplications,
  AndroidConstants }
com.qnx.service.pps.{
  PPSMessage, PPSObject, PPSSubscriber, PPSServerSubscriber,
  PPSSyncSubscriber, PPSInvokeUserDefaults,
  player.PPSAndroidStatusMonitor, player.PPSAndroidStatusPublisher,
  player.PPSNavigatorStateMonitor }
```

### 7.1 Complete dex string tables

`dex-strings.tsv.gz` — every string constant from every dex-bearing artifact:

```
sources: 94 (odex + jar + apk!classes.dex)
strings: 328,676
```

This is the exhaustive string set for the Java layer (not a filtered subset);
`strings-surface.tsv` remains the *interesting* projection of the native side.

`elf-strings.tsv.gz` — the **complete** per-ELF string tables, not a filtered
subset:

```
ELF files: 241
unique strings: 401,733   (printable runs >= 4, deduped per file)
```

### 7.2 JNI registration tables

`jni-natives.tsv` — 1,973 `JNINativeMethod` triples recovered from
`libandroid_runtime.so` by scanning writable data for `{name → .rodata,
signature → .rodata, fnPtr → executable}` triples:

```
nativeDispose       10   nativeDispose(I)V …
_nativeClassInit    10   (…)V
nativeCreate         9
glDeleteTextures     6
_eglCreateWindowSurface (…)Landroid/opengl/EGLSurface;
```

Each row carries the exact Java signature and the native function VA, which is
the Java↔native boundary for the framework.

### 7.3 JNI class attribution

`jni-classes.tsv` — each native name is joined against the Java class/method table
(`java-methods.tsv.gz`) to recover the declaring class:

```
natives: 1973
with class candidates: 1973   (100%)
```

The last 53 (EGL/GL JNI plus RIM-specific natives) were initially missed because
the method table was capped per source; a targeted re-scan over the dex method
tables recovered them and exposed RIM's own classes:

```
_eglCreateWindowSurface -> com.google.android.gles_jni.EGLImpl
_glGetString            -> com.google.android.gles_jni.GLImpl
arm / disarm            -> com.qnx.service.pps.PPSObject
nAnimationStarts        -> com.qnx.android.util.PerfMonitor
nfcConnect              -> com.qnx.android.nfc.BBNfcConnector
nativeZygoteInit        -> com.android.internal.os.RuntimeInit
```

(Binary-side attribution was also attempted via relocation/GOT/PC-relative
analysis; this build forms the array addresses in ways that defeat a static
match, so the Java declaration table is the reliable source.)

---

## 8. Binder

- `/dev/binder` is served by a **userspace QNX resource manager**:
  `system/bin/binder` (symbols: `binder_devctl@0x4128`,
  `binder_thread_write@0x2a0c`), protocol version **7**.
- dcmds: `0xC0046209` VERSION (4 B), `0xC0186201` WRITE_READ (24 B, 32-bit
  layout), `0xC108620C` CFG (creates `/dev/shmem/binder_<pid>`, peer-maps it,
  writes client VA at cfg+0x100), `0xC03C620B` TXN (60 B).
- One devctl message = `[binder_write_read][write stream | payloads][read area]`;
  `write_buffer`/`read_buffer` and txn `data.ptr`/`offsets` are **offsets into
  that message** (driver uses `resmgr_msgread`).
- Command words are RIM-encoded (`BC_TRANSACTION 0x80286300`,
  `BR_TRANSACTION 0x40287202`).
- Because the driver is userspace, it is **replaceable** — the 32↔64 translation
  layer is optional for an A11 player.

**Decompiled proof** (`notes/session77-binder-decompiled.md`): Ghidra recovery of
`system/bin/binder` and `libbionic.so` confirms the whole chain —

- `main()` drops to uid/gid 1000 and attaches **`/dev/binder`** with mode
  `0x51b0`, 2 dispatch threads, then `retainBinderSystemCapabilities()`
  (`procmgr_ability`).
- `isAndroidClient()` gates every devctl on client type ≤1/800, euid 800, or the
  Android-player gid (primary or supplementary).
- `BINDER_VERSION` is answered with **7** in code.
- CFG creates `/dev/shmem/binder_%lld`, `shm_unlink`s it, `shm_ctl`s the size,
  maps it with `mmap64` **and `mmap_peer` into the client**, returning the client
  VA at cfg+0x110 and keeping the VA delta.
- `ioctl_binder()` builds a `0x106` devctl message and rewrites every binder
  object pointer into a **message offset** before `MsgSendv_r` — the exact
  behaviour inferred earlier.

---

## 9. Permissions

- Capability `android_player`, allow-list is plaintext in `/etc/authman/sys.res`
  (`deny *` / `allow sys.android.…ns`), definitions in `/etc/authman/sys.acl`
  (with `inherit_yes`), cap→group map in `/etc/system/config/launcher_caps`.
- **`/base` is `rcfs` (read-only)** — `sys.res` cannot be edited even as root;
  AutoRoot v4 patches such files by mounting a small rcfs image over the
  directory (e.g. `fs1.rcfs` on `/base/bin`).
- Empirically: an installed non-RIM package gets **EACCES** on `/dev/emmc/*` and
  `/dev/binder` and is killed at `resmgr_attach` (session 76, gate 1).

### 9.1 The full policy surface (dumped from the device)

`policy-surface.md` — dumped from `/etc/authman/*`, `/etc/system/config/*` and
the player's `system/etc/security`:

```
sys.acl     800 capability definitions, 34 `inherit` ability lines
sys.res     437 capability allow-lists: 1,264 allow, 327 deny, 29 prompt
authman.cfg PPS control whitelist (username -> commands) + privileged dnames
launcher_caps  capability -> supplementary-group offset map
mac_permissions.xml  4 signers (platform/media/shared/release) + <default>
```

`android_player` in `sys.acl` receives the NOTIFY_*, NAVIGATOR_*, RADIOCTRL and
device-model macros; in `sys.res` it is `deny *` plus a single
`allow sys.android.<id>.ns` line.

**There is no `system/etc/selinux/` and no `sepolicy` in the player** — the
Android userland runs without an SELinux policy; real MAC is QNX authman.

---

## 10. APK install → app drawer (evidence-backed)

**BB10's installer does not accept a raw APK file** — it parses the file as a
BAR and fails (`result::failure 500 'Package-Id'`). The APK must first become an
**unpacked BAR directory under `/var/android`** (what `Apk2Bar` produces); `sud`
then installs *that* via `action::install_apk` (see §10.2 for the live proof).

**APKs live in the Android runtime's own store:**

```
/data/app/com.amazon.mShop.android-1.apk      32,501,935 B
/data  -> android_system:android_system (drwxrwx--x)
```

**The registration into BB10 comes from the Android framework.** Strings in the
runtime's own `framework.odex` / `services.odex`:

```
com/qnx/internal/installer/Apk2Bar              <- APK -> BAR descriptor conversion
com/qnx/internal/installer/AndroidManifest      <- reads package/label/icon
com/qnx/internal/installer/AndroidResourceParser
com/qnx/internal/installer/IQNXInstallerService <- binder service on the Android side
/pps/system/installer/registeredapps/
/pps/system/installer/upd/current/android_install_
/pps/system/installer/upd/current/android_uninstall_
/pps/system/navigator/applications              <- the drawer catalogue
/pps/system/navigator/control
EXTRA_APPDATA / INSTANCE_KEY_APPDATA
```

And the resulting BB10 state (live device):

```
registeredapps:
com.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ::andrBBCxSkTFXlWLsUUBuXB2ukQ,1.0.503.12,,1,32539822,source::apk
appdata:
/accounts/1000/appdata/com.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ
```

**Pipeline — now fully evidenced end-to-end:**

1. **APK enters the runtime** (package installer / adb). Stored at
   `/data/app/<pkg>-1.apk`; 66 packages present in `pm list packages`.

2. **RIM's `IQNXInstallerService` converts it.** The framework creates a BAR
   descriptor on the fly — the generated manifest literally says:

   ```
   "Archive-Created-By": "Embedded Apk2Bar version 1.0"
   ```

   and contains, for `com.amazon.mShop.android`:

   ```
   "Package-Author": "Amazon Services LLC"
   "Entry-Point-Type": "Qnx/Android"
   "Entry-Point": "android://com.amazon.mShop.android?activity-name=com.amazon.mShop.home.HomeActivity"
   "Entry-Point-Icon": "{144x144}android/res/480/amzn_icon_android.png:{96x96}…"
   "Entry-Point-User-Actions": "access_shared,play_audio,post_notification,use_camera,access_location_services,record_audio,access_internet"
   "Archive-Asset-Name": "android/MShopAndroidPhoneApp-….apk"
   ```

   → label, icon (pulled from `res/` inside the APK), launcher activity and
   **BB10 capabilities derived from Android permissions**.

3. **It is registered with BB10** at
   `/pps/system/installer/registeredapps/applications`:

   ```
   com.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ::andrBBCxSkTFXlWLsUUBuXB2ukQ,1.0.503.12,,1,32539822,source::apk
   ```

   and the full detail at `/pps/system/installer/appdetails/applications`
   (`extras:"source::apk"`, `dnamepath:"/apps/<dname>"`, `caps:[…]`).
   BB10 then creates `/accounts/1000/appdata/<pkg>.<appid>`.

4. **The drawer entry is the navigator catalogue**
   `/pps/system/navigator/applications/applications` — verbatim:

   ```
   com.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ::{144x144}android/res/480/amzn_icon_android.png:…,Amazon,,,,,,1,,qnx/android,android://com.amazon.mShop.android?activity-name=com.amazon.mShop.home.HomeActivity,,,1
   com.amazon.venezia.andrBDf8ciHlJnqInA366fIKotA::{96x96}android/res/drawable-xhdpi/icon.png:…,Appstore,…
   ```

   Fields: dname, icon-set, **label**, …, type `qnx/android`, entry point
   `android://<pkg>?activity-name=<activity>`, visibility.

5. **Launch** = navigator sends `msg::invoke` / `dat::android://<pkg>` to
   `/pps/system/navigator/control` (exactly what `scripts/launch-app.sh <pkg>`
   does), and the runtime starts the named activity.

### 10.1 Live launch trace (2026-10-30)

Performed against the running runtime over `adb` (no container changes):

```
$ adb shell am start -n com.amazon.mShop.android/com.amazon.mShop.home.HomeActivity
Starting: Intent { cmp=com.amazon.mShop.android/com.amazon.mShop.home.HomeActivity }

I/ActivityManager: START u0 {flg=0x10000000 cmp=com.amazon.mShop.android/…HomeActivity} from pid 19353817
D/ActivityManager: contAppLocked: 16547931
I/ActivityManager: Start proc com.google.android.gsf … pid=19374288 uid=1000 gids={41000,3003,1015,…}
I/ActivityManager: START u0 {act=intentActionStartActivity … cmp=…/MShopWebGatewayActivity} from pid 16547931
I/ActivityManager: Displayed com.amazon.mShop.android/…HomeActivity: +537ms
I/ActivityManager: Displayed com.amazon.mShop.android/…WebGatewayActivity: +721ms
```

⇒ the drawer entry's `android://<pkg>?activity-name=<activity>` resolves to a
real ActivityManager start, a zygote fork (`contAppLocked`), and a displayed
activity. The app's own process log (SSL/network errors on 4.3) confirms it is
the real APK running.

Note: `tracelogger` / `traceprinter` are **not shipped** on this build (only
`slog2info`), and QNX `/proc/<pid>` exposes no fd listing, so kernel-level
open()/MsgSend tracing is not available on-device. The logcat bridge is the
available runtime evidence.

### 10.2 Live install — SUCCESS (2026-10-30)

Built a genuinely new, API-18-signed APK (`com.example.mapprobe`, 8,595 B:
`javac` → `d8 --min-api 18` → `aapt2 link` → `zipalign` → `apksigner
--min-sdk-version 18`).

**`adb install` is not a usable entry point on this build.** It hung; the
runtime's bridge created `/pps/system/android/upd/current` but delivered no job,
`installd` blocked in `REPLY`, the Android core died, nothing registered. (Root
unaffected.)

**The installer itself was decompiled** (`deckard` is Python 3.2 bytecode;
`uncompyle6` recovered the source). The APK transaction is:

```python
def _do_install_apk(self, action, pairs):
    if os.path.commonprefix([self["package_location"], "/var/android"]) != "/var/android":
        raise UnauthorizedTransactionError("Apk apps cannot be installed from %s", ...)
    if not os.path.isdir(self["package_location"]):
        raise InternalTransactionError("install_apk can only be used on a subdirectory.")
    self._package_op(action, pairs)
```

⇒ The unit of install is **the unpacked BAR directory that `Apk2Bar` writes under
`/var/android`** (`META-INF/MANIFEST.MF` + `android/<apk>`), not the APK file.
`processor.pyc` also contains *"Android app detected, starting android player"* —
sud starts the player when it sees an APK.

We reproduced that directory (`META-INF/MANIFEST.MF` with
`Entry-Point: android://com.example.mapprobe?activity-name=…MainActivity`,
`Entry-Point-Type: Qnx/Android`, the APK at `android/signed.apk`, icon at
`native/icon.png`) and issued the real job:

```
action::install_apk
package_location::/var/android/mapprobe
extras::
```

**Result — full registration sequence observed live:**

```
result::success
progress::100
apk::done
actual_dname::com.example.mapprobe.gYABgMAPPROBE00000000000001
actual_gid::10147
actual_name::com.example.mapprobe
actual_type::application
actual_version::1.0.0.0
```

1. **`/apps/com.example.mapprobe.gYABgMAPPROBE00000000000001/`** created with
   `android/signed.apk`, `META-INF/MANIFEST.MF`, `native/icon.png`,
   `public/native/` (gid 10147).
2. **`/data/app/com.example.mapprobe-1.apk`** — 8,595 B, copied into the Android
   runtime's package store (`android_system:android_system`).
3. **`registeredapps`**:
   `com.example.mapprobe.gYABgMAPPROBE00000000000001::gYABgMAPPROBE00000000000001,1.0.0.0,,1,9999,`
4. **`appdetails`** — full JSON with
   `"Entry-Point":"android://com.example.mapprobe?activity-name=com.example.mapprobe.MainActivity"`,
   `"Entry-Point-Type":"Qnx/Android"`,
   `"caps":["permanent","access_shared"]`.
5. **Drawer catalogue** `/pps/system/navigator/applications/applications`:
   `com.example.mapprobe.gYABgMAPPROBE00000000000001::{86x86}native/icon.png,Map
   Probe,,,auto,,,1,,qnx/android,android://com.example.mapprobe?activity-name=com.example.mapprobe.MainActivity,,,1`
   → **the app now appears in the app drawer**.

`/accounts/1000/appdata/<dname>` is created on first launch (as observed with
`a11probe`), not at install time.

Two failed variants are worth recording because they pin the rules:
`package_location` pointing at the APK file → `failure 500 install_apk can only
be used on a subdirectory`; any path outside `/var/android` → `failure 532 Apk
apps cannot be installed from <path>`.

The `.bar`-based `sys.android` player itself is `hidden` in its system actions
and never appears in the drawer — only APK-derived entries do.

Evidence sources: `framework.odex` / `services.odex` strings; live
`/pps/system/installer/{registeredapps,appdetails}/applications`;
`/pps/system/navigator/applications/applications`; `/data/app`.

---

## 11. External surface the runtime touches

From `external-surface.md` / `strings-surface.tsv` (unique strings across all
241 ELFs):

| kind | unique |
|---|---|
| device nodes / `/dev/*` | 73 |
| PPS objects | 29 |
| properties (`persist.`/`ro.`/`sys.`) | 101 |
| filesystem paths | 332 |
| intents | 1 (plus Java-side constants in the framework) |

Representative device nodes: `/dev/binder`, `/dev/ashmem`, `/dev/android/{epoll,
lowmemorykiller,acquire_partial_wake_lock,release_wake_lock,data,sd,extsd,
eventfd,system}`, `/dev/log/{main,system,radio,events}`, `/dev/authman`,
`/dev/forensics`, `/dev/name/global/`, `/dev/console`, `/dev/kmsg`.

Representative PPS objects: `/pps/services/android/{status,control,query,
shrimp}`, `/pps/services/navigator/{assets,control}`, `/pps/services/
audio/{status,devices/*}`, `/pps/services/cellular/radioctrl/control`,
`/pps/services/pim/{session,status}`, `/pps/services/geolocation/status`,
`/pps/services/usb/info.state`, `/pps/services/confstr/{_CS_LOCALE,
_CS_TIMEZONE}`, `/pps/system/{installer,navigator,development,android}/…`.

Live device census: **133** objects under `/pps/services`, **39** under
`/pps/system`. BB10 services the runtime talks to (all verified running):
`authman` (capabilities), `launcher` + `bslauncher` (app/service start),
`navigator` (drawer/UI), `sud` (installer daemon), and the PPS server itself.

---

## 12. What is still not mapped

1. **Kernel-level runtime trace** — `tracelogger`/`traceprinter` are not present
   on this BB10 build and QNX `/proc/<pid>` exposes no fd table, so open()/
   MsgSend ordering cannot be captured on-device. Replaced by the logcat launch
   trace (§10.1); a QNX SDP host trace remains the only alternative.
2. **Register-indirect call targets** — 13,460 `blx/bx reg` sites cannot be
   resolved statically without dataflow analysis; the 3,964 relocated pointer
   tables (§5.4) cover the vtable/function-pointer dispatch that *can* be
   resolved.
3. **Objective-level completeness** — this is a static map plus a small number of
   live observations; behaviour that only appears at runtime (error paths,
   timing, vendor blob internals) is out of reach without a kernel trace.

---

## 13. Generated files (all in `recon/player-map/`)

| file | contents |
|---|---|
| `inventory.tsv` | 1,173 rows: path, size, sha256, kind |
| `completeness.md` | manifest vs dump (1,172/1,179, 7 case-variants) |
| `elf-deps.tsv` | 241-node NEEDED graph |
| `undefined-boundary.tsv` | 989 QNX-provided symbols + importers |
| `REPORT.md` | ELF summary (providers, missing libs) |
| `java-classes.tsv` | capped class table (superseded by `java-classes-full.tsv`) |
| `java-methods.tsv.gz` | capped method table (superseded by `java-methods-full.tsv.gz`) |
| `java-classes-full.tsv` | **20,995 classes** (class, super, method count, field count) |
| `java-methods-full.tsv.gz` | **227,790 methods** with descriptors, no cap |
| `java-fields-full.tsv.gz` | **111,314 fields** with types |
| `elf-strings.tsv.gz` | **401,733** complete per-ELF strings |
| `callgraph.tsv.gz` | 336,497 call edges (237 ELFs ≤2 MB) |
| `callgraph-large.tsv` | 450,625 call edges (the 4 large libraries) |
| `callgraph-hubs.md` | most-called symbols |
| `dex-strings.tsv.gz` | **328,676** complete dex string constants (94 sources) |
| `jni-natives.tsv` | **1,973** JNI native triples (name, signature, fn VA) |
| `jni-classes.tsv` | JNI natives joined to declaring Java classes (**1,973/1,973**) |
| `resmgr-shrimp.md` | `android_resmgr` / `shrimp` internals (devices, PPS, paths) |
| `policy-surface.md` | authman capabilities (800), allow-lists (437), `mac_permissions.xml` |
| `indirect-calls.tsv.gz` | 95,388 relocated dispatch targets (3,964 tables, 648 vtables) |
| `../decompiled/*.c` | Ghidra C for binder, libbionic, graphics glue and 9 HALs (17 files, 2.3 MB) |
| `indirect-summary.md` | indirect-call counts per binary |
| `apk-packages.tsv` | 65 APKs → package id + version |
| `strings-surface.tsv` | 536 unique interesting strings with source file |
| `external-surface.md` | aggregated dev/pps/prop/path surface |
| `init-services.md` | 12 init services + options + triggers |
| `hal-contracts.md` | 13 HAL modules + NEEDED + entry points |
| `descriptor-actions.md` | the player's BB10 capability contract |
| `replacement-contract.md` | minimum a replacement player must supply |
