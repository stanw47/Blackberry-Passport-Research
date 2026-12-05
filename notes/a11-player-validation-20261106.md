# A11 player container validation — 2026-11-06

## What now works on-device

- Lean A11 root/top booted at 1440 headless (`a11dispd` + `a11artprobe zygote`).
- `LineageSettingsProvider` was added back to the lean root. Without it,
  `DisplayPolicy` crashed system_server on `LineageSettings.System`.
- The directly-forked Home UID now gets a real `UidRecord`:
  - `AMS.mProcessList.mActiveUids` (`ActiveUids`)
  - `ProcessRecord.uidRecord` is set by scanning `mLruProcesses`
  - log: `A11BRIDGE UIDREC created uid=10006`
- system_server survived Home startup and launched `a11.home` (`u0a6`).
- A11 rendered 1440 frames to `a11dispd`
  (`DISPLAY: sent frame to a11dispd`).

## Manifest/registrar handshake — PASS

Live request:

```text
/accounts/devuser/a11art/root/data/a11_manifest_request
id=test8
dir=/var/android/testmanifest
```

Bridge log:

```text
A11BRIDGE MANIFEST begin dir=/var/android/testmanifest
A11BRIDGE MANIFEST parsed pkg=com.example.mapprobe
  act=com.example.mapprobe.MainActivity label=Map Probe
A11BRIDGE MANIFEST writing /var/android/testmanifest
A11BRIDGE MANIFEST wrote .../META-INF/MANIFEST.MF
A11BRIDGE MANIFEST id=test8 ... -> success
```

Response:

```text
id=test8
result=success
```

Generated tree:

```text
/var/android/testmanifest/android/mapprobe.apk
/var/android/testmanifest/android/res/160/ic_launcher.png
/var/android/testmanifest/android/res/240/ic_launcher.png
/var/android/testmanifest/android/res/320/ic_launcher.png
/var/android/testmanifest/android/res/480/ic_launcher.png
/var/android/testmanifest/META-INF/MANIFEST.MF
```

The manifest matches the factory SkyTube shape: no
`Entry-Point-System-Actions`, `Entry-Point-Type: Qnx/Android`,
`android://pkg?activity-name=...`, four icons, APK asset and SHA-512
digests.

The stock installer's `apk::create_manifest` request/response is also
confirmed live against 4.3:

```text
apk::create_manifest
uri::file:///var/android/<dir>
-->
apk::done_manifest
result::success|failure <n>
uri::...
```

## Stock `install_apk` — parsed, but failure -2

Submitting the generated BAR directory:

```text
action::install_apk
package_location::/var/android/testmanifest
extras::
```

Result:

```text
actual_dname::com.example.mapprobe.andrB7hRHZNQQvguBJytoU54KVQ
actual_gid::10151
actual_name::com.example.mapprobe
actual_version::1.0.0.0
apk::done
progress::100
result::failure -2
```

The installer parsed every manifest field correctly and assigned a gid, so
the manifest shape is accepted. It removed `/var/android/testmanifest`
after the failure. The SkyTube factory tree contains exactly the same file
set (`android/<apk>`, `android/res/...`, `META-INF/MANIFEST.MF`), so no
`native/icon.png` is required.

Most likely remaining cause: a stale MapProbe package in the 4.3 package
store, or an `install_apk` precondition. The next run must check:

```text
/data/system/packages.xml
/data/system/packages.list
/data/app
/data/data/com.example.mapprobe
```

If present, uninstall MapProbe and re-run the `install_apk` job. Do not
reuse the same BAR directory after a failure; regenerate it through the
registrar.

## A11 PackageManager install — invoked, needs cause logging

`a11-install://com.example.mapprobe` reached:

```text
PMINSTALL pkg=com.example.mapprobe
  apk=/accounts/devuser/a11art/root/data/app/com.example.mapprobe-1.apk
PMINSTALL invoke ... scanPackageLI(File,int,int,long,UserHandle)
PMINSTALL ... scanPackageTracedLI(ParsedPackage,...)
  -> InvocationTargetException
```

The APK was copied to A11 `/data/app`, but both scan overloads threw. The
host jar was then updated with:

- an “already installed” fast path before scanning;
- `findCardApk(pkg)`: scan `/apps/*/android/*.apk` and match the package
  via `PackageParser`, for cards installed by the stock BB10 installer;
- `InvocationTargetException.getCause()` logging.

This updated jar is now deployed.  On the next boot the stale
`a11-install://com.example.mapprobe18` request was processed and **PASSED**:

```text
CARDAPK com.example.mapprobe18 ->
  /apps/com.example.mapprobe18.andrComExampleMapprobe18000/android/mapprobe18b.apk
PMINSTALL pkg=com.example.mapprobe18
  apk=/accounts/devuser/a11art/root/data/app/com.example.mapprobe18-1.apk
PMINSTALL invoke ... scanPackageLI(File,int,int,long,UserHandle)
PackageManager: ... changed; collecting certs
PMINSTALL result Package{... com.example.mapprobe18}
A11INSTALL result=ok
```

A11 `packages.xml` now has:

```text
<package name="com.example.mapprobe18"
  codePath="/accounts/devuser/a11art/root/data/app/com.example.mapprobe18-1.apk"
  ... userId="10009" version="1">
```

and `/accounts/devuser/a11art/root/data/app/com.example.mapprobe18-1.apk`
is 4,812 B.  **A11 PM install is proven for a stock card APK.**

The subsequent ActivityManager launch attempt drove QNX into
`Not enough memory` (A11 system_server + Home + a second app process /
dexopt).  The device needed a power-cycle.

A second attempt used only the in-process Home direct-launch path
(index `android://com.example.mapprobe18` -> installed APK at
`root/data/app/com.example.mapprobe18-1.apk`) to avoid the second app
process.  It also exhausted QNX memory, so the shell could not fork.  The
device needs another power-cycle.

The latest bridge adds an early `pm.dexopt.*=verify` guard before
PackageManager starts (jar 55,933 B, top tar 237,393,920 B).  The next
attempt must test with that guard and the direct-launch index.  If it
still runs out of memory, the next host-side fix is trimming the full
Lineage `services.jar` service set, not the lean package set.

## Rebuilt package

```text
out/container/root_min.tar   164,833,280 B
out/container/top_min.tar    237,383,680 B
total                        400,298,114 B
```

Root includes:

```text
A11Home, MapProbe, CertInstaller, ExtShared, KeyChain
ExtServices (stub), ExternalStorageProvider, LineageSettingsProvider
MediaProviderLegacy, NetworkPermissionConfig, PackageInstaller
PermissionController, SettingsProvider, Shell
```

Top includes `faketest.jar` 54,515 B (latest bridge),
`a11artprobe` 134,212 B, `a11dispd` 17,496 B.

Player layer:

```text
out/container/player/a11_player_start.sh
out/container/player/a11_registrar.sh
out/container/player/install_player_hook.sh
out/container/player/uninstall_player_hook.sh
```

All shell syntax checks return 0.

## Blocker

The Passport became unresponsive after A11 and 4.3 ran together for the
validation (qconn 4455 and SSH 22 both stopped answering). A manual
power-cycle is required.

## Update — stock card path PASS

The earlier `failure -2` was the test APK, not the manifest or BAR shape.
The old MapProbe was an API-36 stub with no versionCode/icon and only a
modern signature.  A rebuilt **API-18, versionCode 1, v1-signed**
MapProbe (`com.example.mapprobe18`) installs successfully:

```text
result::success
actual_dname::com.example.mapprobe18.andrComExampleMapprobe18000
actual_gid::10154
```

The stock `install_apk` BAR path also needs a **`native/icon.png`** asset
and `Entry-Point-Icon: {WxH}native/icon.png`.  The `android/res/...` icons
alone are parsed but not copied/registered by this path.  The successful
tree now contains:

```text
/apps/com.example.mapprobe18.andrComExampleMapprobe18000/
  META-INF/MANIFEST.MF
  android/mapprobe18b.apk
  native/icon.png
  public/native/icon.png
/data/app/com.example.mapprobe18-1.apk
registeredapps: ...::andrComExampleMapprobe18000,1.0.0.1,,,29990,
navigator: ...::{144x144}native/icon.png,Map Probe 18,...,qnx/android,
  android://com.example.mapprobe18?activity-name=...MainActivity
```

The A11 manifest generator now writes `native/icon.png` (raw APK icon or
a 144x144 fallback), reads its PNG dimensions, and uses
`Entry-Point-Icon: {WxH}native/icon.png`.  Latest jar: 55,006 B.

### A11 card sync

`/apps` is not readable by the A11 uid, and `/data/app` is the 4.3 store.
Added `a11_sync_cards.sh`: before A11 boots, it copies only explicitly
allowed stock cards into `A11/root/app/<pkg>/<pkg>.apk` and appends the
`root/app/index.txt` entry.  The allow list is
`A11/a11_sync_allow.txt`; `A11_SYNC_PACKAGES` overrides it for a manual
test.  With no allow list, no existing user card is copied (this preserves
the “do not stage SkyTube/Telegram” rule).  The player hook writes the
allow list for a newly installed card.

### Stop-4.3 warning

Stopping the 4.3 core with `shrink:-16` while A11 was running twice left
qconn/SSH unresponsive.  For the next validation, boot A11 alongside 4.3
for a short test (no LMK), or test the player hook separately.  The device
needs a power-cycle to recover from the last run.

## Retry sequence after reboot

1. Reconnect qconn/SSH (Connect.jar with `bb_fresh6`).
2. Confirm root/4.3 is healthy.
3. Check/remove any stale MapProbe from 4.3.
4. Deploy the latest `faketest.jar` (55,006 B), updated `a11_boot.sh`,
   `a11_player_start.sh`, `a11_registrar.sh`, and `a11_sync_cards.sh` to
   `/accounts/devuser/a11art`; create `a11_sync_allow.txt` with only
   `com.example.mapprobe18`.
5. Start A11 **alongside 4.3** for this short test; do **not** use the
   lowmemorykiller yet.  Confirm `UIDREC created`, Home, 1440 frames.
6. Confirm PM scanned `A11/root/app/com.example.mapprobe18` (packages.xml
   entry and UID); launch
   `android://com.example.mapprobe18?activity-name=com.example.mapprobe18.MainActivity`
   via `$ANDROID_DATA/a11_launch_uri` and check A11LAUNCH/START/frames.
7. For the user tap test, install a **new** card through the stock App
   Installer while A11 is the player; add that package to
   `a11_sync_allow.txt` (or have the registrar write it), let the sync copy
   it into A11 `root/app`, and verify the card launches.
8. Only then install the player hook and run the user's SkyTube/Telegram
   tap-install test.  If the device hangs, power-cycle; 4.3 is the fallback.
