# A11 APK download -> parse -> install -> BB10 card/launch plan

Status: plan for review. The device has been reflashed but is otherwise
untouched. No step below has been executed on the fresh image.

## 0. The one-sentence answer

Use the **stock BB10 installer and card/catalog** for the user experience, but
replace the 4.3 `Apk2Bar` APK parser with an **A11 manifest service**
(`A11 PackageParser` + `Resources` + signature/ABI checks) that generates the
factory `MANIFEST.MF`, icon, and card metadata; the stock installer creates a
normal card, and the card launches through the A11 player/AMS. The user taps
the APK in Downloads/SD, sees the normal install/card, and opens it from the
normal BB10 app drawer.

## 1. Goal and acceptance criteria

User-visible target:

1. Download an Android 11+ APK in the BB10 browser or copy it to the SD card.
2. Tap the `.apk` in Downloads or the file manager.
3. The normal BB10 installer flow runs; a normal app card is created with the
   correct icon and label.
4. The card appears in the normal BB10 app drawer.
5. Tap the card; the app opens in the normal BB10 card, running through A11.
6. No terminal, no manual staging, no separate visible container app.
7. Unsupported APKs show a normal installer error, not a half-created card.
8. Updates/uninstall behave like normal BB10 cards.

Programmatic acceptance:

- The card's `Entry-Point` resolves to the A11 package/launcher activity.
- A11 `PackageManager` contains the package with the expected version, UID,
  data dir, and native ABI.
- The app process starts through A11 AMS, the card displays its window, and
  touch/keyboard input reaches it.
- The stock 4.3 fallback and root/QNX chain remain intact.

## 2. Why this is not just "tap the APK"

The stock 4.3 path is:

```
BB10 file manager/browser -> stock App Installer/Apk2Bar
  -> 4.3 PackageParser/PackageManager (API 18)
  -> BAR/card/catalog
  -> 4.3 ActivityManager
```

The 4.3 parser cannot reliably parse a modern APK:

- binary `AndroidManifest.xml`/`resources.arsc` features and resources,
- adaptive/vector icons and `roundIcon`,
- v2/v3 signatures,
- `minSdk`/`targetSdk` 30+ behavior, `android:exported`,
- split APKs/App Bundles,
- modern permissions/features and native-library layouts.

The stock installer's manifest hook is the seam. The existing repo has already
proven the hook shape:

```
/pps/system/android/upd/current/apk_manifest_<id>
  apk::create_manifest
  uri::file:///var/android/<dir>

apk::done_manifest
result::success
uri::file:///var/android/<dir>
```

`a11_registrar.sh` currently answers this request, and `A11Bridge` generates a
factory `MANIFEST.MF` from an APK. The plan is to make that generator a
first-class, modern, fast, A11-parsed service rather than a Home-app side
effect.

## 3. Target architecture

```
BB10 browser / file manager / SD card
  -> <name>.apk in /accounts/1000/shared/downloads or removable/sdcard
  -> user taps .apk
  -> stock App Installer (normal UI) or hidden APK intake
  -> creates /var/android/<dir>/android/<name>.apk
  -> manifest request apk::create_manifest
  -> A11 manifest service:
       - A11 PackageParser (API 30)
       - Resources/AssetManager for label + icon (adaptive/vector/PNG)
       - minSdk/targetSdk, ABI, permissions, launcher activity, signature
       - writes factory MANIFEST.MF + native/icon.png + res icons
  -> stock installer reads manifest, creates /apps/<dname> card
  -> stock navigator/registeredapps/detailcat/appdetails entries
  -> card appears in the normal BB10 drawer
  -> user taps card
  -> stock shell/launcher sends android://... on /pps/services/android/control
  -> A11 on-demand/relay starts A11 (if needed)
  -> A11 PM installs the card APK (or first-launch install)
  -> A11 AMS launches the activity
  -> a11dispd joins the shell card group; app renders in the BB10 card
```

Nothing here requires a new visible app. The only additional runtime pieces are
a hidden manifest/install service and the A11 runtime itself.

## 4. Components and responsibilities

| Component | Responsibility | Existing evidence | New work |
|---|---|---|---|
| Stock App Installer | Normal install UI, `/var/android/<dir>`, manifest request, card/catalog creation | `install_card.py`, `install_bar.py`, `a11-player-validation-20261106.md` | Verify modern APKs reach the manifest hook |
| APK intake/MIME | Route `.apk` taps from Downloads/SD to the stock installer or hidden intake | BB10 file manager behavior unknown | Capture flow; add hidden intake only if needed |
| A11 manifest service | Parse APK, metadata, icons/labels, manifest generation | `A11Bridge.generateManifestForDir`, `a11_registrar.sh` | Parser-only mode; modern resources/icons; ABI/minSdk validation |
| Stock installer/catalog | Create card, icon, `Entry-Point`, drawer entry | `build_apk_card.py` factory manifest | Hardening; error UX |
| A11 PM/install | Install APK into A11 PM; UID/data/native libs | `A11Bridge.installStagedPackage`, `findCardApk` | Modern APK install path; split/signature handling |
| A11 launch/display | Card URI -> A11 AMS -> app -> stock card | `a11dispd`, `control_relay.sh`, `a11_on_demand.sh`, `A11Bridge` AMS | Finish status/control/group join; supervisor |
| Stock fallback/root | 4.3 fallback, AutoRoot/btool, QNX daemons | stock player tree | Keep untouched |

## 5. Manifest parsing design

### 5.1 Parser choice: A11, not 4.3

Use the A11 `android.content.pm.PackageParser` inside an **A11 parser-only
process**, not the 4.3 parser and not a full A11 system_server boot.

Proposed mode:

```text
a11artprobe parse <apk-path> <out-dir> [<split-dir>]
```

- Uses the same A11 bootclasspath/libs as `run_zygote.sh`.
- Loads `faketest.jar`/`A11Bridge` and calls a new
  `A11Bridge.parseAndGenerateManifest(apk, outDir)`.
- Does not start A11Home/system_server/PM; it just uses `PackageParser`,
  `AssetManager`, `Resources`, signature/resource APIs.
- Exits after writing the manifest and icons.
- The registrar starts it on demand, waits for `result=success`, and returns
  the installer response.

Why parser-only:

- The stock installer may run while A11 is not running; full A11 boot takes
  too long and too much memory.
- The current manifest watcher lives in the A11 Home app child and requires
  A11 to be up. A parser-only process makes tap-install independent of A11
  boot.
- It avoids the Home/PM resource-loader crashes the current code comments
  about; the parser process uses a fresh `AssetManager`/`Resources`.

Fallback if `PackageParser` cannot run standalone: start A11 headless/Home and
use the existing manifest watcher, but gate this behind a measured timing test;
do not silently block the stock installer.

### 5.2 Required metadata

For every APK, extract and validate:

| Field | Source | Card/manifest use |
|---|---|---|
| package name | `Package.packageName` | `Package-Name`, `Entry-Point` |
| version code/name | `Package.mVersionCode`, `mVersionName` | `Package-Version`, `Application-Version` |
| application label | `ApplicationInfo.labelRes` via `Resources`, else `nonLocalizedLabel`, else APK filename | `Entry-Point-Name`, `Application-Name` |
| icon | `ApplicationInfo.icon`/`roundIcon` via `Resources`/`AdaptiveIconDrawable`/`VectorDrawable`, else ZIP PNG, else letter fallback | `native/icon.png`, res PNGs, `Entry-Point-Icon` |
| launcher activity | `IntentFilter` MAIN + CATEGORY_LAUNCHER; else first exported activity | `Entry-Point` activity-name |
| exported/enabled | `ActivityInfo.exported/enabled` | reject disabled/non-exported launch target |
| minSdk / targetSdk | `uses-sdk` | reject minSdk > 30; warn targetSdk > 30 |
| requested permissions/features | `requestedPermissions`, `uses-feature` | `Entry-Point-User-Actions` map; A11 runtime permission policy |
| ABI/native libs | `ApplicationInfo.primaryCpuAbi`, `nativeLibraryDir`, `lib/armeabi-v7a` | reject 64-bit-only/no armv7 when native code is required |
| splits | `Package.splitNames`, split APK list | single APK first; split support gate |
| signature | `PackageParser.collectCertificates` / A11 PM verification | reject invalid; show installer error |
| `android:exported` | activity/application | API 31+ launcher must be exported |
| `application` attrs | `appComponentFactory`, `extractNativeLibs`, `usesCleartextTraffic`, `networkSecurityConfig`, `requestLegacyExternalStorage`, `preserveLegacyExternalStorage` | compatibility warnings/handling |

### 5.3 Icon and label resolution (the current gaps)

The current `A11Bridge.generateManifestForDir`:

- uses `ApplicationInfo.nonLocalizedLabel` or the APK filename for the label;
  modern resource labels are often not in `nonLocalizedLabel`;
- calls `findIconBytes` to find a PNG entry in the ZIP; adaptive/vector icons
  may have no suitable PNG, and the fallback is a solid color;
- does not resolve `iconRes`/`roundIcon`/`labelRes` through `Resources`;
- does not validate ABI/minSdk/signature;
- handles one APK only.

Plan:

```java
AssetManager am = new AssetManager();
am.addAssetPath(apkPath);
Resources res = new Resources(am, metrics, config);
ApplicationInfo app = pkg.applicationInfo;
CharSequence label = app.nonLocalizedLabel;
if (label == null && app.labelRes != 0)
    label = res.getText(app.labelRes);
Drawable icon = null;
if (app.icon != 0) icon = res.getDrawable(app.icon, theme);
if (icon == null && app.roundIcon != 0) icon = res.getDrawable(app.roundIcon, theme);
if (icon == null) icon = findPngInZip(apk);
if (icon == null) icon = letterIcon(label);
Bitmap bmp = drawToBitmap(icon, 144, 144);
```

- Handle `AdaptiveIconDrawable`: draw with its layers into a 144x144 bitmap;
  apply a safe background if needed.
- Handle vector drawables: `Drawable.draw(Canvas)` works; use a theme/config.
- If resource loading fails, fall back to the ZIP PNG search, then letter.
- Write `native/icon.png` and `android/res/{160,240,320,480}/ic_launcher.png`.
- Use the default locale for the card label; if the device locale is needed,
  pass it to `Resources`/`Configuration`.
- The parser process must be tested for crashes; if `Resources` is unstable in
  the A11 parser environment, use a host-tested ZIP/resource parser fallback
  and keep the A11 parser for manifest fields.

### 5.4 Manifest generation

Use the existing factory format (`A11Bridge.generateManifestForDir`), but
harden it:

- `Package-Name`, `Package-Id`, `Application-Id`, versions: as current.
- `Package-Architecture`: set from the APK ABI (`armle-v7` only if supported;
  error otherwise).
- `Entry-Point-Name`: resolved label.
- `Entry-Point-Icon`: `{WxH}native/icon.png`.
- `Entry-Point-Type: Qnx/Android`.
- `Entry-Point: android://<pkg>?activity-name=<activity>` (URL-encode).
- `Entry-Point-User-Actions`: map permissions to the existing actions
  (`access_shared`, `access_internet`, `play_audio`, `post_notification`,
  `use_camera`, `record_audio`, `access_location_services`, contacts, etc.).
- `Archive-Asset-Name` + SHA-512 for every asset, including the APK and icons.
- No `Entry-Point-System-Actions` for user apps; `permanent` only for
  preinstalled system packages.
- Write `META-INF/MANIFEST.MF` in the installer's `/var/android/<dir>`.
- Validate the manifest against the stock installer's expected asset list; the
  existing MapProbe18 prepared-BAR path proves the format.

## 6. Installer integration

### 6.1 Primary path: stock installer manifest hook

This is the cleanest, most "normal" path:

1. User taps `.apk` in Downloads/SD.
2. The stock App Installer creates `/var/android/<dir>` and the APK copy.
3. It writes `apk_manifest_<id>` with `apk::create_manifest` and
   `uri::file:///var/android/<dir>`.
4. A hidden **APK manifest service/registrar** is already running as the
   player/uid 800 (started at boot via `/var/addons` or a reversible stock
   script hook). It sees the request.
5. It starts the A11 parser-only process on the APK.
6. The parser writes `META-INF/MANIFEST.MF`, `native/icon.png`, and res icons
   into the installer's dir.
7. The registrar writes:
   `apk::done_manifest`, `result::success`, `uri::file:///var/android/<dir>`.
8. The stock installer creates the card/catalog entries; the card appears in
   the normal drawer.
9. The card URI launches A11 on demand; A11 PM installs the APK on first open
   (or in the background if A11 is already running).

Requirements/gates:

- The registrar must be running before the user taps. Start it via a root
  `/var/addons` boot hook (runs as root, then `on -u 800 /bin/sh
  a11_registrar.sh`), or a reversible stock player-script hook. Do not replace
  init or android_launcher.
- The registrar must not time out while the parser runs; the current loop
  waits 120 s. Parser-only should be seconds; measure.
- The stock installer must actually reach `apk::create_manifest` for a modern
  APK. P0 must prove this with a modern APK; if the 4.3 `Apk2Bar` rejects the
  APK before the hook, use the fallback in 6.2.
- The stock installer may still show its 4.3 permission/install page; the
  manifest `Entry-Point-User-Actions` should be sane. The A11 permission model
  is separate.

### 6.2 Fallback: hidden APK intake -> prepared BAR

If the stock installer parses the APK with 4.3 code before/without the
manifest hook:

1. Register a **hidden** `.apk` MIME handler/service (no visible app; system
   action `hidden`, like a service). The user tap still comes from the file
   manager/browser.
2. The handler starts the A11 parser-only process.
3. It creates a **factory-compatible unpacked BAR** in a temp dir:
   `META-INF/MANIFEST.MF`, `android/<apk>`, `android/res/...`, `native/icon.png`.
4. It submits the stock installer's prepared-BAR job:
   `action::install`, `package_location::<bar>`, `extras::` (the
   `install_bar.py` path already works for MapProbe18).
5. The stock installer registers the card/catalog; the card appears.
6. The hidden handler is a service, not a user-visible container; confirm this
   is acceptable before implementation. If a visible "Open with" app appears,
   that violates the no-separate-app goal and we need a different hook.

The prepared-BAR path avoids the 4.3 APK parser entirely. It is the robust
fallback; it should be tested in P0 with a modern APK.

### 6.3 Intake locations

- Downloads: `/accounts/1000/shared/downloads/<name>.apk`.
- SD card: `/accounts/1000/removable/sdcard/<path>.apk`.
- File manager/browser "Open" must route `.apk` to the stock App Installer or
  the hidden intake. Capture the actual BB10 MIME/open behavior in P0.
- The intake must copy/read the APK as the player/root with proper
  permissions; the stock installer expects `/var/android/<dir>` world-readable.
- Large APKs (Telegram ~80 MB) must be copied without memory spikes; use
  streaming/file copy, not a single Parcel/byte array.

## 7. A11 PackageManager install

After the card exists, the APK must be installed into A11 PM:

- The card's APK is under `/apps/<dname>/android/<apk>` (stock installer copy).
- The A11 bridge finds it (`findCardApk`) and installs:
  - current path: copy to A11 `data/app`, extract native libs, create data
    dirs, call `PackageManagerService.scanPackageLI` (A11Bridge
    `installStagedPackage`);
  - target path: use the A11 `PackageInstaller`/PM session if the runtime
    supports it, for proper v2/v3 signature verification, splits, native libs,
    and metadata.
- A11 API 30 PM parses modern APKs; the install must be tested with SkyTube
  and Telegram, not just MapProbe18.
- If the full PM/installd path is unavailable in the lean A11 runtime, keep
  the scan path but add explicit:
  - signature verification/acceptance,
  - ABI extraction,
  - permission grant,
  - data dir creation,
  - version/update handling,
  - failure reporting to the card.
- Install timing:
  - **Recommended UX**: card appears immediately after the stock installer;
    first card open shows a short "Preparing app" and performs the A11 PM
    install, then launches. This avoids booting A11 during the download/install
    step and works even if A11 is not running.
  - If A11 is already running, the intake can pre-install in the background.
  - Do not silently fail and leave a loading card; show a normal error card
    with "install failed" and a log reference.

## 8. Launch/display contract

The card launch is the existing stock-shell contract:

1. Stock navigator/card sends `android://<pkg>?activity-name=<act>`; the shell
   writes `msg=launch`, `android_uri`, `pid`, `angle`, `group_name` to
   `/pps/services/android/control`.
2. Root `control_relay.sh` / A11 on-demand reads the URI/group and writes
   `/dev/shmem/a11_launch_uri`/`a11_group_name`.
3. A11 starts on demand as devuser/player; `a11dispd` creates/joins the player
   framebuffer window and the shell card group.
4. A11 publishes `state::running`/AP/window state.
5. A11Bridge/AMS launches the activity; the app renders in the stock card.
6. If A11/app dies, the card must show an error/restart, not a permanent
   loading spinner. The warm shell handler/dead player lifecycle from the
   exhaustive map must be supervised.

This is the same contract documented in
`notes/a11-player-exhaustive-contract-map.md` sections 3-5. The install plan
does not change the shell/card/QNX/root chain.

## 9. Format support matrix

| Format | First release | Notes |
|---|---|---|
| Single `.apk`, minSdk <= 30, armv7/universal | **Yes** | Primary target |
| Single `.apk`, targetSdk 30/31+ | Yes with compatibility warnings | Device API 30; targetSdk newer is usually allowed if minSdk <=30 |
| `.apk`, minSdk 31+ (Android 12+) | **No** | API 30 runtime cannot install; needs a newer A11/Lineage runtime |
| 64-bit-only APK | **No** | A11 is 32-bit ARMv7; need a 32-bit/universal build |
| APK with `armeabi-v7a` + `arm64-v8a` | Yes if 32-bit path exists | PM/ABI extraction |
| Adaptive/vector icon APK | Yes | Requires resource/icon resolver; fallback letter |
| v2/v3 signed APK | Yes | A11 PM verifies; stock card parser only needs manifest |
| Split APK / `.apks` / App Bundle | Phase 6 | Requires multi-APK session/staging; card uses base package |
| `.xapk` (APK+OBB) | Phase 6/7 | Needs extractor + OBB placement; not first |
| APK needing GMS | Unsupported unless no GMS dependency | SkyTube/Telegram are candidates without GMS |
| APK needing WebView | Depends on A11 WebView provider | Add WebView if app uses it |
| APK with native libs | Test | QNX/A11 bionic compatibility; 32-bit only |
| APK needing camera/BT/GPS/sensors | Partial | A11 HAL stubs; QNX HAL work required |
| APK needing telephony/SMS | Partial/No | QNX telephony; A11 telephony not in lean runtime |

## 10. Permissions, storage, network, WebView, media

These determine whether "install + open" becomes "usable app":

- **Permissions**: A11 API 30 runtime permissions. No stock SystemUI/A11
  SystemUI in the lean set. Recommend an explicit policy:
  - grant normal permissions at install;
  - auto-grant runtime permissions for the user's selected apps (personal
    device) with a visible notice, or
  - route permission requests to A11 PermissionController in the card.
  Test SkyTube/Telegram first-run permission flows.
- **Storage**: map A11 `/sdcard` to the BB10 shared folder
  (`/accounts/1000/shared`); request `MANAGE_EXTERNAL_STORAGE` or use scoped
  storage; test downloads, cache, media.
- **Network**: A11 lean runtime removed NetworkStack/Telecom; QNX owns the
  network. Verify A11 `ConnectivityManager`/DNS/sockets and TLS. Add a fake
  connectivity service or QNX bridge if apps refuse to run without it.
- **CA/TLS**: the A11 root currently lacks `etc/security/cacerts`; copy a CA
  bundle or verify Conscrypt roots. SkyTube/Telegram HTTPS depends on this.
- **WebView**: the lean A11 root has no WebView provider; add
  `com.android.webview`/Trichrome or verify the app does not need it.
- **Media/audio**: SkyTube video needs ExoPlayer/MediaCodec/audio; A11 `stubs`
  are not real HALs. This is a separate compatibility gate; install/open can
  pass while video/audio fails.
- **Notifications/background**: no A11 SystemUI in the lean set; Telegram
  notifications/background may be limited. Test.

## 11. Phased plan, gates, and tests

### P0 - Capture the stock flow (no A11 changes)

- Fresh v4 + root; verify normal home/rooted notification/`__root`.
- Use MapProbe18 (API 18) from Downloads/SD; capture:
  - file manager/browser tap, MIME handler, App Installer UI;
  - `/pps/system/installer/upd/current/job.*` and
    `apk_manifest_*` request/response;
  - `/var/android/<dir>` contents, `META-INF/MANIFEST.MF`, card/catalog;
  - launch logs, card screenshot.
- Repeat with SkyTube/Telegram APK; observe where it fails (4.3 parser,
  manifest request, installer). Capture the exact request and whether the
  stock installer reaches `apk::create_manifest` without A11.
- Gate: we know the real stock flow and the failure point; no A11 changes.

### P1 - Standalone A11 manifest parser

- Implement `a11artprobe parse <apk> <outdir>` / `A11Bridge.parseAndGenerateManifest`.
- Parse MapProbe18, SkyTube, Telegram; resolve package, version, label, icon,
  launcher, min/target SDK, permissions, ABI, signature, splits.
- Compare with host `aapt2 dump badging` / `apkanalyzer manifest print`.
- Generate factory MANIFEST/assets; validate with the prepared-BAR installer.
- Gate: metadata matches host tools; correct label/icon/launcher; unsupported
  cases return a clear error; parser does not need full system_server.

### P2 - Stock installer card creation

- Start the registrar/manifest service at boot/on demand without replacing
  init or android_launcher.
- Test modern APK tap from Downloads/SD:
  - primary `apk::create_manifest` hook;
  - fallback prepared-BAR intake.
- Verify card in the normal drawer with correct icon/label/Entry-Point;
  no visible separate app; normal installer UI/notification.
- Gate: tap APK -> normal install -> card; error UX; update/uninstall.

### P3 - A11 PM install

- Install SkyTube/Telegram into A11 PM (first open or background).
- Verify `pm list packages`, UID, data dir, native libs, signature, version.
- Test update/reinstall, uninstall, corrupt signature, minSdk rejection,
  arm64-only rejection.
- Gate: A11 PM contains and can load the app; no PM/ART crash.

### P4 - Launch/display/input

- Tap card -> A11 on-demand -> AMS -> app window in the stock card.
- Verify screenshot, touch, keyboard, relaunch, close/reopen.
- Gate: app visible and usable in the normal card; no 4.3 fallback.

### P5 - Runtime compatibility

- Permissions, storage, network/TLS, WebView, media/audio, notifications,
  native libs, background.
- Gate: SkyTube launches and plays video/audio; Telegram launches and can
  reach its login/main UI; document remaining limitations.

### P6 - Formats/edge cases

- Split APK/`.apks`/XAPK; multiple APKs; OBB; adaptive icon; large APK;
  SD card; low memory; installer timeout; retry.
- Gate: supported formats documented; unsupported formats fail cleanly.

### P7 - Long-run/rollback/acceptance

- Repeated install/launch/uninstall; memory; 4.3 fallback; reboot; root.
- Gate: acceptance criteria in section 1.

## 12. Risks and decisions

1. **API ceiling**: the A11 runtime is API 30. APKs with `minSdk 31+` cannot
   install. Confirm the target is "Android 11+ APKs with minSdk <=30"; if you
   need Android 12+ minSdk 31+, a newer A11/Lineage runtime is a separate
   project.
2. **Stock installer parser**: the 4.3 `Apk2Bar` may reject a modern APK
   before the manifest hook. P0 decides primary vs hidden-intake/prepared-BAR.
3. **Hidden intake service**: if the stock manifest hook is insufficient, a
   hidden MIME service is needed. It is not a visible container app; confirm
   this is acceptable.
4. **Install timing**: card immediately + first-open A11 PM install vs
   pre-install while A11 is running. Recommended: immediate card + short
   first-open preparation; pre-install in background if A11 is up.
5. **Permissions**: auto-grant runtime permissions vs A11 PermissionController.
   Recommend auto-grant only for user-selected APKs with a visible notice, or
   a minimal A11 permission UI.
6. **WebView/media/network/CA**: these are runtime gaps, not install gaps.
   They determine whether SkyTube/Telegram are usable; include their porting
   in P5, not the first install gate.
7. **Split APKs**: single APK first; split/App Bundle later. Telegram/SkyTube
   official APKs should be checked with `aapt2` for splits/ABI.
8. **A11 PM install path**: current `scanPackageLI` is a harness; a full
   PackageInstaller/PM session may be needed for modern signatures/splits.
   P3 decides based on tests.
9. **Icon/label resource loading**: A11 `Resources`/adaptive icon loading must
   be validated in the parser process; fallback ZIP/letter if unstable.
10. **Memory**: parser-only is lightweight; A11 PM/launch is the memory-heavy
    part; first-open install must not compete with the 4.3 fallback.

## 13. Evidence and logging to collect

Host-side:

```text
aapt2 dump badging <apk>
apkanalyzer manifest print <apk>
unzip -l <apk>
keytool -printcert -jarfile <apk>
readelf -h / file <apk>/lib/armeabi-v7a/*
```

On-device/stock flow:

```text
ls -l /pps/system/installer/upd/current/
cat /pps/system/installer/upd/current/job.*
cat /pps/system/installer/upd/current/apk_manifest_*
ls -lR /var/android/<dir>
cat /apps/<dname>/META-INF/MANIFEST.MF
grep <pkg> /pps/system/installer/registeredapps/applications
grep <pkg> /pps/system/navigator/applications/applications
grep <pkg> /pps/system/installer/appdetails/applications
```

A11-side:

```text
A11BRIDGE MANIFEST parsed pkg=... act=... label=...
A11BRIDGE MANIFEST wrote ...
A11BRIDGE PMINSTALL ...
A11BRIDGE A11LAUNCH ...
pm list packages
dumpsys package <pkg>
/data/a11/a11_player.log
```

Visual: card icon/label screenshot, app window screenshot, touch test.

## 14. Guardrails

- Keep the stock shell/card/installer, `android_launcher`, stock `init`/
  `init.cfg`, factory restart/start/kill scripts, QNX daemons, AutoRoot/btool,
  and 4.3 fallback.
- Do not replace `/system/bin/init`, `app_process`, `android_launcher`, or
  overwrite QNX-side 4.3 daemon libs.
- Do not use raw PPS writes for launch/install; use the factory installer and
  shell paths.
- Do not add a visible container app; a hidden manifest/intake service is the
  only allowed addition if the stock hook is insufficient.
- Do not claim "installed and working" until P2-P5 evidence exists.
- Keep the exhaustive map (`notes/a11-player-exhaustive-contract-map.md` and
  appendices) as the contract reference.

## 15. Immediate next step after approval

1. Reflash/full boot is already done; verify normal BB10 home + root and leave
   the device untouched for P0.
2. Run P0 only: capture the stock `.apk` install flow with MapProbe18 and
   SkyTube/Telegram; do not modify the player.
3. Based on P0, choose the primary manifest hook vs hidden intake.
4. Implement P1 parser-only mode and validate metadata against `aapt2`/
   `apkanalyzer`.
5. Then P2 card creation, P3 A11 PM install, P4 launch, P5 compatibility.

This plan deliberately delays any device modification until the stock flow is
measured and the A11 parser/card path is proven on the bench. The effort is
front-loaded into parsing and installer integration, because that is the part
that makes tap-install effortless and normal.
