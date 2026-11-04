# Session 97 - Complete Android 4.3 + A11 runtime dependency audit

This is the full dependency audit that was missing from session 95.  Session
95 mapped the stock player/QNX **interface**, not the complete runtime tree.
This note records:

- the complete stock Android 4.3 player runtime inventory and ELF graph,
- the complete A11/Lineage top-tree + root inventory,
- the actually loaded A11 set from the working and guarded boot logs,
- the minimal A11 manifest and the unused bulk,
- the corrected QNX/4.3/A11 boundary.

Raw RIM/BB10 files and the full A11 file lists are kept under
`notes/private/runtime-audit/` (git-ignored).  This note is our own analysis
and does not embed proprietary binaries.

## Safety/status while auditing

- A11 runtime is stopped (`a11artprobe`, `a11dispd`); no A11 autostart.
- Stock 42,776-byte `navigatorshell` is restored.
- Stock 4.3 player: `/pps/services/android/status` = `state::running`,
  `mode::daemon`; navigator `homescreen::ready`, `running_apps_size:17`;
  cellular UICC `card0`/`version`; ~1.8 GB free; root channel working.
- Host watchdog was READY during the guarded runs and never reported stock
  degradation.  The later guarded A11 run was stopped manually after it hung
  in `ProcessCpuTracker`; the stock tree stayed healthy.

## Method

Stock 4.3:

- Read-only pull from
  `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/system`:
  `bin`, `lib`, `framework`, `etc`, `usr`, `fonts`, `xbin`, `build.cfg`.
- 103 MB tar; 640 files; 233 ELF.
- `arm-none-eabi-readelf -h/-d` on every ELF for class/type/machine/NEEDED/
  SONAME/RPATH.
- Parsed the factory `android-player-cmd.sh` boot classpath.
- Parsed the stock 243-process baseline and the 264-process app snapshot.

A11:

- `out/a11player_top`: 585 files, 215,100,690 bytes.
- `out/root_backup.tar`: 644 files, 350,394,034 bytes.
- Parsed `zy647b.txt` (older successful full boot) and
  `zy_boot_guard5.txt` (current guarded boot with stub `libandroid_servers`
  and `startReg` graphics).
- 405 loaded paths, 172-file ELF NEEDED closure, 65 jars.
- Curated the minimal top/root manifest and the unused candidates.

Reproducible scripts (committed):

```text
tools/a11-player/art/audit_stock43.py
tools/a11-player/art/summarize_stock43.py
tools/a11-player/art/audit_a11.py
tools/a11-player/art/curate_a11.py
```

Private outputs:

```text
stock43_runtime.tar              103 MB raw pull
stock43_inventory.txt            640 files, size/kind/NEEDED
stock43_elf_deps.txt             233 ELF NEEDED/SONAME/RPATH
stock43_layers.txt               layered classification
stock43_core_union.txt           140-file 4.3 runtime core
stock43_unused_libs.txt          107 system/lib ELF outside static roots
stock43_bootclasspath.txt        11 boot jars + odex sizes
stock43_process_map.txt          running 4.3 process map
stock43_roots_closure.txt        12 root closures
a11_tree_inventory.txt           top + root + source inventory
a11_loaded.txt                   loaded paths from both logs
a11_loaded_closure.txt           172-file ELF closure
a11_minimal_manifest.txt         generated manifest
a11_minimal_manifest_curated.txt curated required/conditional
a11_minimal_root_curated.txt     required/conditional/unused root
a11_unused_candidates.txt        unused top/root candidates
a11_summary.txt                  raw audit summary
a11_audit_numbers.txt            curated numbers
```

## Part 1 - Stock Android 4.3 player

### Identity

`build.cfg` says:

```text
ro.build.id=10.3.3.213
ro.build.version.sdk=18
ro.build.version.release=4.3
ro.product.cpu.abi=armeabi-v7a
player-2.0.0_dev.eng.SER
```

It is **Dalvik with odex**, not ART.  Most `system/framework/*.jar` are
313-byte placeholders; the code is in the matching `.odex` files
(`framework.odex` 11.1 MB, `core.odex` 3.6 MB, `services.odex` 3.5 MB,
`apache-xml.odex` 1.38 MB, etc.).  `framework-res.apk` is 9.75 MB.

### Layered architecture (the important result)

The 4.3 runtime is **QNX-hosted**.  Every Android binary links QNX
`libc.so.3`/`libm.so.2`/`libcpp-ne.so.4`, plus the 4.3 Android bionic bridge.
The layers are:

| Layer | Count | Members / role |
| --- | ---: | --- |
| QNX host base | 12 names | `libc.so.3`, `libm.so.2`, `libcpp-ne.so.4`, `libslog2.so.1`, `libsocket.so.3`, `libpps.so.1`, `libscreen.so.1`, `libnbutil.so.1`, `libchost_log.so`, `libforensics.so.1`, `libmmrndclient.so.1`, `libaudio_manager.so.1` |
| QNX player seam | 7 | `bin/init`, `bin/android_resmgr`, `bin/exe_shim`, `bin/linker_helper`, `lib/libandroidloader.so`, `lib/libhwcwindow.so`, `lib/libpowermanager.so` |
| QNX-integrated Android services | 11 | `servicemanager`, `binder`, `installd`, `keystore`, `logcat`, `logd`, `drmserver`, `mediaserver`, `lowmemorykiller`, `epolld`, `shrimp` |
| Android 4.3 bionic bridge | 2 | `libbionic.so`, `libm_android.so` |
| Replaceable 4.3 Android runtime | 183 broad / 140 core | `app_process`, `dalvikvm`, `dexopt`, `bootanimation`, `libdvm`, `libandroid_runtime`, `libbinder`/`libutils`/`libcutils`/`liblog`/`libui`/`libgui`/`libskia`/EGL/GLES/media/...; framework jars/odex; apps |
| Framework | 59 | 11 boot jars + 11 boot odex + command jars/odex + `framework-res.apk` |
| Tools | 47 | `am`, `pm`, `settings`, `svc`, `monkey`, `bmgr`, `bu`, `content`, `ime`, `input`, `wm`, `dumpsys`, `bugreport`, ... |
| Data | 331 | `etc`, `usr`, `fonts`, `xbin`, `build.cfg` |

The **QNX player seam** is not plain Android:

- `init` links `libEGL`, `libscreen.so.1`, `libpps.so.1`, `libsocket.so.3`
  and QNX libc.  It is the QNX player init, not a generic Android init.
- `android_resmgr` links `libpps`, `libsocket`, `libbionic`, `libcutils`,
  `libnbutil`, `libmmrndclient`, `libforensics`.
- `servicemanager`, `binder`, `installd`, `keystore`, `logcat`, `drmserver`,
  `mediaserver`, `lowmemorykiller`, `epolld`, `shrimp` all link QNX
  `libpps`/`libnbutil`/`libmmrndclient` and Android `libbinder`/`libutils`.
  They are QNX-integrated Android services.

This corrects the earlier boundary wording: **do not replace stock `init`,
`binder`, `servicemanager`, `installd`, `keystore`, `logcat`, `drmserver`,
or `mediaserver` blindly**.  They are part of the QNX player seam.  The
**replaceable in principle** layer is the Dalvik/framework/app_process/
system_server/app process tree.  In the current hybrid the stock player is
kept alive for the card/display, so the A11 runtime runs parallel rather than
replacing those internals.

### Boot classpath and framework

`android-player-cmd.sh` boot classpath has 11 jars; every one has an odex:

```text
core.jar                 3,128 + core.odex            3,566,248
core-junit.jar             313 + core-junit.odex         27,576
bouncycastle.jar           313 + bouncycastle.odex    1,099,216
ext.jar                659,797 + ext.odex             1,510,336
framework.jar           18,482 + framework.odex      11,098,392
telephony-common.jar       313 + telephony-common.odex 1,278,048
voip-common.jar            313 + voip-common.odex       171,680
mms-common.jar             313 + mms-common.odex        130,440
android.policy.jar         313 + android.policy.odex     562,984
services.jar               313 + services.odex         3,463,104
apache-xml.jar          18,027 + apache-xml.odex      1,378,680
```

The `system/framework` directory is 59 files / 35.70 MB.  The command jars
(`am`, `pm`, `settings`, `svc`, `monkey`, `bmgr`, `bu`, `content`, `ime`,
`input`, `media_cmd`, `wm`, `requestsync`, `uiautomator`, `javax.obex`,
`OSMgmaps`) are tools, not the runtime core.  `framework-res.apk` is 9.75 MB.

### Process map (stock baseline)

The baseline has 243 processes; the app snapshot 264.  The Android/QNX
runtime entries are:

```text
lowmemorykiller, android_resmgr, epolld, logd, binder, shrimp
/system/bin/servicemanager
zygote -Xzygote /system/bin --zygote --start-system-server
/system/bin/drmserver
/system/bin/mediaserver
/system/bin/installd
/system/bin/keystore /data/misc/keystore
/system/bin/logcat -X -v brieftid
system_server
com.android.systemapps
/apps/sys.android.../native/sbin/adbd
com.android.phone
com.amazon.mShop.android       (app snapshot)
free.rm.skytube.legacy.oss     (app snapshot)
```

`system_server` is a zygote/app_process child, not a separate binary.
`adbd` lives in the player `native/sbin`, not `system/bin`.

### Core union and unused 4.3 libs

The 12 root closures (init, app_process, servicemanager, drmserver,
mediaserver, installd, keystore, logcat, binder, bootanimation,
android_resmgr) produce an **81-file union**.  Adding the 59 framework
jar/odex files gives the **140-file 4.3 runtime core = 61,762,082 bytes
(58.9 MiB)**.

`system/lib` has 177 ELF.  **107** are not statically reachable from those
roots; they are dynamically loaded HALs, EGL variants, DRM, camera, audio,
gralloc/hwcomposer, etc.  They are **not removal candidates** here: the stock
4.3 tree is untouched and those HALs are part of the stock player.  The
"unused" list is an analysis of static roots only.

### Sizes

`system` runtime subset (pulled; no app/media):

```text
bin        67 files    1.77 MB
lib       181 files   43.38 MB
framework  59 files   35.70 MB
etc       236 files    0.49 MB
usr        40 files   12.32 MB
fonts      54 files   14.22 MB
xbin        2 files    0.10 MB
build.cfg              1 KB
total     640 files  108.0 MB
```

The full player system adds `system/app` (129 files, 42.2 MB) and
`system/media` (214 files, 9.2 MB), so the **full stock player system is
~160 MB**.  The **4.3 runtime core is 61.8 MB**; the rest is tools/data/
fonts/HALs/stock apps/media.

The player `native/sbin/android_launcher`, factory scripts, stock
`navigatorshell`, and QNX-facing libs are the control/display boundary
documented in session 95.  The 4.3 `system/etc` pull has no `init.rc` or
`permissions/` directory; the stock `init` configuration is compiled in or
carried by the QNX player.  This remains an open item, but it does not affect
the stock player (which boots healthy).

## Part 2 - A11/Lineage runtime

### Full tree

```text
top  585 files  215,100,690 bytes  (205.1 MiB)
root 644 files  350,394,034 bytes  (334.2 MiB)
source fixes     92 files   22,278,776 bytes
total full      565,494,724 bytes  (539.3 MiB)
```

Top by directory:

```text
(top)         29 files   60.80 MB   jars + libart + binaries/scripts
androidlibs  171 files   45.64 MB
apexroot      44 files   38.24 MB
libs          35 files   15.33 MB
servlibs     238 files   46.97 MB
stubs         47 files    5.20 MB
syslib        16 files    2.50 MB
shim           3 files    0.41 MB
perm           2 files    0.01 MB
```

Root by directory:

```text
app                  58 files   33.14 MB
data                156 files    1.68 MB
etc                  47 files    0.12 MB
fonts               257 files   77.75 MB
framework             2 files   42.28 MB
i18n                  3 files   25.16 MB
priv-app             92 files  127.92 MB
priv-app-disabled     6 files   41.84 MB
system_ext            5 files    0.006 MB
tzdata                6 files    0.50 MB
(root files)         12 files    0.002 MB
```

### Loaded set

The two boot logs (older successful `zy647b` + current guarded
`zy_boot_guard5`) yield **405 loaded paths**, a **172-file ELF NEEDED
closure**, and **65 jars**.  The loaded native set is much smaller than the
tree; the current guarded run uses the generated stub `libandroid_servers`
plus the real `libandroid_runtime` `startReg` graphics, and avoids the real
HIDL `servlibs` chain.

The full lists are in `a11_loaded.txt`, `a11_loaded_closure.txt`, and
`a11_minimal_manifest_curated.txt`.

### Minimal manifest (required)

Top required **123.9 MB / 186 files**:

```text
top jars/libart/binaries/scripts   60.8 MB
  framework.jar 27.44, services.jar 17.04, telephony 3.26,
  ext.jar 2.20, voip 0.76, conscrypt 0.41, ims 0.24,
  faketest 0.04, hidl base/manager 0.04, http 0.45,
  wifi 0.65, tethering 0.05, statsd 0.07, ipsec 0.46,
  ethernet 0.04, test jars 0.31, atb 0.001,
  libart.so 7.16, probe/dispd/scripts 0.19
apexroot                           30.6 MB
  core-oj/core-libart/core-icu4j/okhttp/bouncycastle/apache-xml
  + boot*.art/.oat/.vdex
libs                               14.6 MB  32 fixed ART/runtime libs
androidlibs                        13.3 MB  33 loaded/closure libs
stubs                               4.27 MB 40 fake QNX/Android libs
shim                                0.33 MB libc.so + libqnxbind + liba11compat
perm                                0.015 MB
```

The `apexroot` boot images need the **`javalib/arm/`** layout.  The
`a11player_top` stage currently has the boot images directly under
`javalib/`; the device was fixed by copying them into `javalib/arm/`.  The
18 `arm/` files are required; the non-arm `javalib/boot*` duplicates should
be moved/removed.  The device also needs `proc_self_task/` (the shim maps
`/proc/self/task` there).

Root required **69.3 MB / 219 files**:

```text
framework/framework-res.apk        41.87 MB
i18n/etc/icu/icudt66l.dat          25.16 MB
data/                                1.68 MB
tzdata/                              0.50 MB
etc/permissions/                     0.07 MB
system_ext/                          0.006 MB
app/A11Home + app/MapProbe           0.017 MB
root top files                       0.002 MB
```

Conditional **78.2 MB**:

```text
fonts/ (full set)                   77.75 MB   choose a UI subset
framework/org.lineageos.platform-res.apk 0.41 MB
```

Unused **294.2 MB (52.0%)**:

```text
top unused 91.2 MB
  servlibs 47.0 MB (real HIDL/AIDL chain; not needed with the stub)
  androidlibs 32.3 MB
  apexroot 7.6 MB (duplicate/arm layout cleanup)
  syslib 2.5 MB
  stubs 0.93 MB, libs 0.76 MB, shim 0.08 MB, other
root unused 202.9 MB
  app (AOSP apps other than A11Home/MapProbe) 33.1 MB
  priv-app                                  127.9 MB
  priv-app-disabled                          41.8 MB
  etc (non-permissions)                       0.05 MB
```

Totals:

```text
full        565.5 MB
required    193.2 MB (34.2%)
conditional  78.2 MB (13.8%)
unused      294.2 MB (52.0%)
```

If the full 77.75 MB font set is pruned to a UI subset (~5-10 MB), the
minimal A11 runtime is **~200-203 MB**, and the unused share rises to
**~64%**.  The **required A11 runtime is ~193 MB**, vs the 4.3 runtime core
61.8 MB and the full 4.3 player ~160 MB.  The full Lineage tree is 565 MB
because it carries the AOSP app/priv-app/font/userland/HIDL bulk that this
player does not need.

### What is actually needed

- ART/apex boot images + core jars: retained.
- Boot classpath/framework/services jars: retained (some test/tethering/wifi/
  statsd/ipsec jars are boot-classpath-optional, ~1.5 MB).
- The fixed ART/runtime `libs`: retained.
- `libandroid_runtime` for real graphics/ColorSpace/SurfaceControl via
  `startReg`: retained.
- A **stub `libandroid_servers`** (no HIDL chain): retained.
- Curated `stubs`, `shim`, `perm`: retained.
- `framework-res.apk`, ICU data, permissions/data/tzdata, A11Home/MapProbe:
  retained.
- Fonts: a **subset**, not the full 77.75 MB.
- `servlibs` HIDL/AIDL, `syslib`, unused `androidlibs`, AOSP apps/priv-app/
  disabled apps: not needed for this player.

### Stage gaps to fix in `stage_a11_player.ps1`

- `apexroot/com.android.art/javalib/arm/` boot images (18 files).
- `libs/libandroid_servers.so` = the generated stub.
- `libs/libartpalette-system`, `libcutils`, `libprocessgroup`,
  `libcgrouprc`, `libtombstoned_client` from `out/fixed`.
- `stubs/libstatslog`, `libstatssocket`, `libstatspull` and
  `stubs/libstats_jni.so` from `out/stats`.
- `proc_self_task/`.
- The fixed `libs` set from `fixed_extra`/`conscrypt`.
- Runtime scripts/probe/dispd and `faketest.jar`; `resttest.jar` is
  missing/optional.
- The duplicated `libart.so` (top-level + `libs/`) can be a link to save
  ~7 MB.
- The `/proc` isolation filter in `a11compat` (see next).

## Cross-map: what the A11 runtime replaces

The A11 runtime is the **ART/apex/framework** replacement for the 4.3
Dalvik/framework layer, but it is running **parallel** to the stock player:

- 4.3 QNX host base + `libbionic`/`libm_android`/`libchost_log`/`libnbutil`
  ↔ A11 `libc.so` (WS1 shim) + `libqnxbind` + `liba11compat` + `stubs`.
- 4.3 Dalvik + `libdvm` + framework jars/odex ↔ A11 `libart`/apex/framework
  jars + `services.jar`.
- 4.3 `app_process`/`system_server`/apps ↔ A11 `a11artprobe`/zygote/
  system_server/apps.
- Stock QNX card/display/shell/PPS/telephony/power/root ↔ unchanged.

The stock `init`/`binder`/`servicemanager`/QNX-integrated services are **not**
replaced in this hybrid.  If a future full in-place replacement is desired,
the QNX player seam (7) and QNX-integrated services (11) must be reimplemented
or preserved explicitly; replacing them was the earlier failure mode.

## Current runtime status and next fixes

- Guard/watchdog: the A11 process group (`A11GUARD: pgid isolated`) and
  `a11_kill`/`a11_killpg` filtering + lowmemorykiller/PPS block prevented
  stock/QNX signal/device writes.  The stock tree stayed healthy in the
  guarded runs.
- Graphics: the parent `AndroidRuntime::startReg` registers real
  ColorSpace/SurfaceControl natives; the fake `SystemProperties`/Zygote
  registrations still win; the generated `libandroid_servers` stub avoids
  the HIDL `broadcastradio` crash.  The system server reached
  `StartActivityManager`.
- Remaining hang: `ProcessCpuTracker`/AMS scans the QNX `/proc` and the
  system server hangs (main thread `CONDVAR`, CPU-tracker threads
  `RUNNING`).  The `/proc/<pid>` isolation filter in `a11compat` is the next
  fix: deny `/proc/<pid>/...` for PIDs outside the A11 process group, so A11
  sees only its own tree.
- The A11 minimal manifest above should be the target; the full 565 MB
  Lineage tree is not.

## Open questions

- 4.3 `init.rc`/permissions location: absent from the pulled `system/etc`;
  compiled into `init`/carried by the QNX player.  The stock player boots, so
  this is documentation-only unless we replace the stock init.
- 4.3 `system/app`/`media` contents are not part of the runtime core and were
  not audited beyond inventory; the stock apps are userland.
- Which A11 font subset is sufficient for A11Home text (the `Typeface`
  fallback assert appeared earlier); a minimal Roboto/Noto/emoji subset is
  recommended instead of the full 77.75 MB.
- Whether `org.lineageos.platform-res.apk` is needed by A11Home/apps; kept
  conditional.
- Whether `libstats_jni`/stats stubs are required by every app or only the
  system server.
- The A11 `apexdata` source (24.5 MB host artifact vs the small roles XML in
  the root backup) needs a separate check before pruning root data.
- The stock 4.3 dynamic HALs (107 ELF outside the static roots) are part of
  the stock player; do not prune the stock tree.
```

