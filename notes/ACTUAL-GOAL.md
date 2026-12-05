# ACTUAL GOAL — do not lose this

## The deliverable

A standalone **Android 11 ART runtime** on the BlackBerry Passport that **replaces the stock 4.3 Android player in place** and makes **real Android apps** (Telegram, Amazon, SkyTube) install and launch through the **normal BB10 installer and home-screen card path**.

A11 is the deliverable. The 4.3 player is only the blueprint for the contract. This is not a graft or a parallel demo runtime.

## Hard requirements

- Keep the stock **launcher, navigator, installer, shell, btool/AutoRoot chain, and root** intact.
- Do **not** modify APKs.
- Do **not** reflash or restore stock 4.3.
- Do **not** use MapProbe as the acceptance test. Actual apps only.
- Screen + installer integration is the most important part.
- The player must live in the **exact stock 4.3 player location**:
  `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns`
- Replace only the player core seam, not unrelated QNX processes/PPS/daemons.

## Correct in-place boot/launch contract

```
navigator card tap
  -> stock sys.android.shell
  -> stock launcher
  -> /apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native/sbin/android_launcher
       - runs as uid/gid 800
       - creates /data and /system
       - execs /system/bin/init
  -> /system/bin/init = A11 core (a11init)
  -> A11 ART runtime
  -> target app
```

The A11 core must:

1. Run **inside the stock player boundary** (uid 800), started by `android_launcher`.
2. Publish the stock `/pps/services/android/control` and `status` objects from inside that boundary.
3. Render into the **stock shell's card window** using the player's HWC/shared-framebuffer path
   (`libhwcwindow` / `libframebuffer_screen` contract), not create a separate sibling window.
4. Consume the shell's `msg=launch`, `android_uri`, `pid`, `angle`, `group_name` message,
   write `/dev/shmem/a11_launch_uri`, join the shell card group, and launch the app.
5. Keep the app frame live; the stock shell card must show the actual selected app, never a stale frame.

## Installer contract

Normal path:

```
tap .apk
  -> stock installer creates /var/android/apk_ia_* and META-INF/MANIFEST.MF request
  -> installer writes apk_manifest_* (apk::create_manifest, uri::file:///var/android/<dir>)
  -> A11 registrar (inside player boundary) generates MANIFEST.MF + icons
     and replies apk::done_manifest / result::success
  -> stock installer creates /apps/<dname>, registeredapps, appdetails, navigator card
  -> tap card -> A11 core -> app
```

The installer then expects the Android side to answer `apk::go` with `apk::done`.
That handshake is what leaves Telegram stuck at Processing. The A11 core must:

- install the APK into the A11 package store,
- signal `apk::done`,
- let the stock installer finish the card.

The signed card `.bar` route is **not** the required path. The working card path is the stock installer's
unpacked `/var/android` APK directory / `action::install_apk`. The `882 RDK.SF` failure only applies to
our hand-built signed card `.bar` and is not needed.

## What is already proven

- Re-signed A11 player `.bar` installed in the exact 4.3 player location:
  `actual_dname::sys.android.gYABgKAOw1czN6neiAT72SGO.ns`, `result::success`, `progress::100`.
- A11 ART boots, reaches `ActivityThread.main`, launches/resumes real apps
  (SkyTube, Amazon) via the A11Bridge URI.
- SQLite + CursorWindow JNI now work; app data uses the player's writable data partition
  (`$ANDROID_DATA/data/<pkg>`), so SkyTube's databases/feed framework initialize.
- Touch is delivered to A11 and the libinput/VelocityTracker crash is avoided with inert JNI stubs.
- Stock card exists in the navigator catalog; installer created `/apps/<dname>` and registeredapps.
- Stock shell writes the launch message and a11dispd joins the card group.

## Current blocker

The visible card is black/stale because the manual `a11dispd` owns a **separate QNX Screen window**
outside the stock player boundary. Its last frame is served to the shell card; switching apps does not
replace the visible surface. The stock 4.3 player renders into the **shell's own HWC card window**.
That is the missing in-place piece.

## Next actions (in order)

1. Recover device access after reboot (qconn 4455 + Connect.jar fresh key; SSH).
2. Verify the stock shell/launcher/installer are running and the player tree is intact.
3. Remove the manual a11dispd/relay/separate-window path from the active player flow.
4. Keep only the stock player boundary; `system/bin/init` = A11 core.
5. Implement stock HWC card-window rendering inside the A11 core.
6. Implement installer `apk::go`/`apk::done` in the same core.
7. Tap one real app card end-to-end: card -> shell -> android_launcher -> A11 -> app visible -> touch.
8. Then install Telegram/Amazon through the normal installer and verify their cards launch.

Do not touch unrelated QNX processes. Do not replace the stock shell/launcher/installer.

## Current state (2026-11-16, after reboot)

- A11 is installed in the stock player dname:
  `/apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns`.
  - stock entry point: `native/sbin/android_launcher` (18,056 B)
  - A11 core: `native/system/bin/init` (14,392 B)
  - A11 payload: `native/system/a11/` (`a11artprobe`, `a11dispd`, `faketest.jar`,
    `root/app/index.txt`, libs/stubs)
- The A11 BAR is locally re-signed, not RIM factory-signed. Installer accepts it;
  metadata was restored with `action::update_app_metadata_2`.
- A11 manifest check of the installed tree: **543 assets, 538 ok, 0 missing,
  5 mismatch**:
  `native/system/a11/a11artprobe`, `native/system/a11/a11dispd`,
  `native/system/a11/faketest.jar`, `native/system/a11/root/app/index.txt`,
  `native/system/bin/init`.
  The launcher's `verify_assets` checks every asset; these five must be
  re-hashed into a fresh `META-INF/MANIFEST.MF` before any launch can succeed.
- Card tap reaches the shell, creates the card window, then times out at ~80%
  (~60 s) with **0 Android processes**, no `/data`, no `/system`, no player PPS.
- Launcher is currently **unpatched**; btool never ran. `__root`/`u_root` EPERM;
  `__android_root` is uid android_root (not QNX root); `g_nto` is setgid nto.
- The AutoRoot getroot rcfs is **already mounted at `/base/bin`** and the
  roottrigger rcfs at `/var/root_trigger`. `/base/bin` is read-only; its
  `mount` is the stock QNX mount. The btool trigger is still the
  `install.sh` symlink `/base/bin/mount -> btool`, which only the stock init
  calls as root. That is the current chicken-and-egg.
- Persistent root chain (AutoRoot v4): `sys.appworld` `libslog2` proxy ->
  `/var/rootdata/install.sh` every boot -> btool -> `/base/bin/__root`.
  `install.sh` still injects the btool symlink into the stock player's
  `start-android-core.sh`; replacing the player breaks it. A root sshd on 2222
  is the known persistent recovery channel once btool has run.

## Root-without-4.3 options

1. **Custom system-data rcfs (best lead).** Build an rcfs image containing a
   `mount` that runs btool (or a wrapper that triggers it when uid 0), install
   it as a `sys.data.getroot`-style package, then trigger a second system-data
   mount so the installer's root mount call executes btool. The getroot rcfs is
   already mounted at `/base/bin`; the image is read-only, so it must be
   replaced, not patched in place. Need rcfs tooling (`imagefs` exists on
   device; QNX SDK `mkrcfs`/`dumpifs` to be checked).
2. **Runtime init swap (best launcher idea).** Keep the factory-signed stock
   player tree (`stock43.bar`) so the launcher's signature/digest checks pass.
   Let stock `android_launcher` create `/system`, then replace
   `/system/bin/init` with the A11 core immediately before exec. The launcher
   verifies the player package, not the runtime `/system` copy. A11 payload
   lives outside the player tree. Verify `/system` writability and pathtrust.
3. **Persistent launcher wrapper / libtp shim.** rcfs overlay of
   `/base/sbin/launcher` with a wrapper that preloads a `libtp` shim returning
   success for `tp_CmsSignedDecodeValidateSignerV2` and `...ByKey`, then execs
   the real launcher. Persistent and scoped, but needs rcfs tooling and a root
   install.
4. **One-time stock 4.3 bootstrap.** Boot the factory `stock43.bar` once, let
   stock init run btool, then switch to A11 in the same boot. Final runtime is
   A11; 4.3 is only the boot key.
5. NVRAM SecureDevice=false and devmode/debug-token are **not** QNX root
   bypasses; Android-kernel LPEs (Dirty COW/iovyroot/keychord) target the
   Android prototype, not this QNX BB10 build.

## App requirements (A11 on Passport)

- **ABI:** Passport is 32-bit ARMv7. Only apps with `armeabi-v7a` native libs
  can run. Check every target APK; recent WhatsApp/Telegram builds may be
  arm64-only or split. Pick the newest 32-bit-compatible versions.
- **Core services:** binder/servicemanager/zygote/system_server/ART, linker/
  libc, installd/PackageManager, ActivityManager, WindowManager,
  SurfaceFlinger/HWC, input, audio, netd, keystore, media, WebView.
- **Hardware bridges:** card window/display, touch/keyboard, audio, camera,
  sensors, GPS, Bluetooth, telephony/SMS (WhatsApp verification), power,
  storage/`/sdcard`, network.
- **App services:** runtime permissions UI/pre-grant, NotificationManager ->
  BB10 notify/Hub bridge, contacts/calendar providers, file picker, WebView,
  media codecs, SQLite, ICU/fonts/emoji, CA store, timezone, clipboard,
  share intents.
- **Background/push:** Doze/standby exemptions, foreground services,
  wakelocks, JobScheduler/AlarmManager. Telegram/Signal/Element can use their
  own persistent connections; WhatsApp/FCM needs microG or a push bridge.
  MicroG + signature spoofing is the pragmatic GMS path.
- **First targets:** Telegram-FOSS, Signal, Element, Firefox, NewPipe, VLC,
  F-Droid. WhatsApp after telephony + microG, with a known 32-bit APK.
- **Installer:** APK install, split APK/App Bundle support, native lib
  extraction, dex2oat, icons, manifest/card registration, permissions.

## Immediate next actions

1. Regenerate `META-INF/MANIFEST.MF` for the final 543-asset tree (fix the 5
   mismatches). This is mandatory regardless of launcher path.
2. Test the custom getroot rcfs root path (decompile the installer's
   system-data `links` handler; build/patch an rcfs image with btool as
   `mount`; install; trigger a second system-data mount; watch
   `/tmp/launcher_patcher.log` and `__root`).
3. In parallel, inspect `android_launcher`'s `/system` creation for the
   runtime init swap.
4. Then card launch -> Telegram-FOSS -> notifications/background -> WhatsApp.

## Split overlay attempt (2026-11-16)

- A11 manifest/fingerprint fixed in place: **543/543 assets**, 0 mismatches;
  `actual_fingerprint::O7aFl_9Dxv...` matches the rebuilt manifest.
- QNX6 primitive proven on `/var/root_test`: `mkqnx6fs` builds a valid 8 MB
  image; the installer's system-data `mount` + `ln` creates files/symlinks in
  the mounted qnx6 image. A 157-file `/base/bin` tool overlay and a 159-link
  tree were built successfully at `/var/root_build`.
- The final single-package attempt to mount an empty qnx6 at `/base/bin` and
  create `/base/bin/mount` in the same `links` pass failed:
  `pre-existing ln dst file`. The read-only getroot rcfs overlay was unmounted
  first; the empty qnx6 mount did not hide the underlying stock
  `/base/bin/mount` before the `ln` line ran. The getroot overlay is currently
  unmounted; stock `/base/bin` is exposed.
- The failed `sys.data.a11basebin` package is **not installed**
  (uninstall reports "cannot determine package name"), so it should not reapply
  at boot. The installed `sys.data.a11build` package only mounts
  `/var/root_build` and is harmless.
- Device remains accessible: qconn/LauncherService and
  `/var/android/a11root/ksh` work; A11 tree intact.
- Recovery: reboot restores the installed full getroot package overlay at
  `/base/bin` (`__root`, `g_nto`, `__apps`).
- Revised design: **split into three ordered system-data packages**:
  1. `zz.a11a.mount` — mount empty qnx6 at `/base/bin`;
  2. `zz.a11b.links` — create the full `/base/bin/...` symlink tree;
  3. `zz.a11c.trigger` — mount a second image at `/var/root_trigger2`,
     invoking `/base/bin/mount` (btool wrapper) as root.
  Names sort after `sys.data.zoneinfo`; at boot they reapply in order.
- `a11a.mount` was built (8.3 MB). `a11b.links` build failed because devuser
  cannot traverse the group-`nto` installed build assets after the getroot
  overlay was unmounted; rebuild it after reboot using `g_nto`/`__apps`.
- Installer job dir no longer accepts new files for devuser; overwrite an
  existing devuser-owned `job.*` (e.g. `job.skytube6`) to submit jobs.
- Next: reboot, verify getroot overlay/`__root`/`g_nto`/`__apps`, rebuild
  `a11b.links` with `g_nto`, then install A/B/C and test root SSH 2222.
