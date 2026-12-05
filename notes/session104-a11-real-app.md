# Session 104 - Real SkyTube running in the A11 player

## Result

The single-process A11 player now boots the A11 framework and launches a
real application, **SkyTube Legacy**, in the same process.  No MapProbe,
A11Home, test card, zygote, or system_server is on the A11 execution path.

Package / activity:

```text
free.rm.skytube.legacy.oss
free.rm.skytube.gui.activities.MainActivity
```

APK:

```text
/var/rootdata/a11art/root/app/SkyTube/SkyTube.apk
```

Index:

```text
free.rm.skytube.legacy.oss|free.rm.skytube.gui.activities.MainActivity|/var/rootdata/a11art/root/app/SkyTube/SkyTube.apk
```

Launch URI:

```text
android://free.rm.skytube.legacy.oss?activity-name=free.rm.skytube.gui.activities.MainActivity
```

## Live evidence

Runtime log:

```text
PLAYER: setup begin
PLAYER: props done
PLAYER: binder natives done
PLAYER: typeface done
PLAYER: setUpApp done
PLAYER: installApp done
PLAYER: startPlayer done
A11BRIDGE PLAYER ready
A11BRIDGE A11LAUNCH uri=android://free.rm.skytube.legacy.oss?activity-name=...
A11BRIDGE DIRECTLAUNCH handleLaunchActivity -> ...MainActivity@...
A11BRIDGE DIRECTLAUNCH handleResumeActivity ok
A11BRIDGE DIRECTLAUNCH display view set free.rm.skytube.gui.activities.MainActivity
DISPLAY: sent frame to a11dispd n=1
```

The captured A11 frame (`a11frame2.png`, 1440x1440) shows the real SkyTube
UI: toolbar "SkyTube Legacy", tabs `TRENDING (US)`, `FEED`, `BOOKMARKS`,
`DOWNLOADS`, and a white content area.

Process/memory evidence:

```text
pid 45785336 /rootdata/use.sshd player
pidin mem: 595M virtual address space, 96M ART heap cap
CPU:ARM Release:8.0.0  FreeMem:1001MB/3072MB
```

`FreeMem` is measured with the stock 4.3 zygote/system_server still running
(they are separate stock processes; the A11 player did not start them).
Replacing the stock player removes them and frees that memory.  The A11
player itself is one process with ~1 GB free RAM on a 3 GB Passport.

## What had to be fixed to get a real app running

1. **Player-mode A11Bridge JNI table.**  `A11Bridge.setUpApp()` and the
   display path need `nativeJniOnLoad`, `nativeDisplayInit`, etc.  The
   app-child path registered them, but the standalone player did not.
   Added the full 12-entry table to `register_player_props()`.

2. **Skipped the parent `AndroidRuntime::startReg()` in player mode.**
   Full `startReg()` pulls in `libsqlite`, which aborts on this
   bionic/QNX TLS canary mix.  The player already registers the targeted
   graphics/Parcel/native table through `register_app_binder_natives()`.

3. **Rebuilt the bridge jar from current `A11Bridge.java`.**
   Deployed as `a11bridge.jar`; the old `faketest.jar`/`resttest.jar`
   are no longer on the boot class path.

4. **`libandroid.so` stub.**  `libhwui` `dlopen()`s `libandroid.so` and
   requires `AHardwareBuffer_fromHardwareBuffer`,
   `AHardwareBuffer_toHardwareBuffer`, and `ANativeWindow_fromSurface`.
   Built `libandroid.so` and put it first in the shim path.

5. **`input_method` service.**  AppCompat's
   `SearchView$SearchAutoComplete` constructs an `EditText`, which needs
   `ServiceManager.getServiceOrThrow("input_method")`.  Added a
   zero-reply `FakeInstalldBinder` under that name.

6. **Settings ContentProvider.**  `Settings$NameValueCache` has no real
   provider in the player.  `A11Bridge.installApp()` now installs an
   in-process `IContentProvider` proxy on every
   `Settings$NameValueCache.mProviderHolder`.  `call()` returns a Bundle
   containing `"value"` -> empty `HashMap`, which is exactly what
   `getStringsForPrefix()` reads.

7. **`framework.nosettings.jar`.**  `getStringForUser` is dex-patched to
   return null, covering the `PhoneWindow`/`Settings.Global.getInt` path.

8. **Trusted exec path.**  Root cannot exec from `/accounts/devuser` or
   `/apps/a11payload` on this boot (pathtrust).  The writable trusted
   slots are `/var/rootdata/use.root` and `/var/rootdata/use.sshd`.
   The runtime is staged at `use.sshd`; the display/shell run as devuser.

## Running configuration

```text
/var/rootdata/a11art                     runtime tree (root-owned)
/accounts/devuser/a11art -> /var/rootdata/a11art   compatibility symlink
/var/rootdata/use.sshd                   staged A11 runtime (trusted exec)
/var/rootdata/a11art/a11bridge.jar       rebuilt framework bridge
/var/rootdata/a11art/framework.jar       framework.nosettings.jar
/var/rootdata/a11art/shim/libandroid.so  NDK helper stub
/var/rootdata/a11art/shim/liba11compat.so
```

Display path:

```text
a11artprobe player -> 127.0.0.1:4470 -> a11dispd (headless frame hub)
                                      -> 127.0.0.1:4471 -> a11shell card
```

`a11shell` runs as devuser with `A11_NO_CORE=1`, creates the visible QNX
card window, and posts the frame.  It does not ask the BB10 launcher to
start the stock 4.3 player.

## Remaining blockers

- The Passport is **password-locked**.  The captured display is the BB10
  lock screen; the A11 shell window is behind it.  Unlock the device to
  see the real SkyTube UI and capture the full screen.
- SkyTube's background `AsyncTask` still logs
  `UnsatisfiedLinkError: SQLiteConnection.nativeOpen` because player mode
  skips the full `startReg()`.  The UI launches and resumes; SQLite-backed
  features (bookmarks/subscriptions) need the SQLite JNI registered
  separately or a stub.
- The BAR replacement is not installed yet.  The bench runtime lives in
  `/var/rootdata`; the final BAR must preserve btool/AppWorld and move the
  payload to a trusted package path.

## Files changed this session

- `tools/a11-player/art/a11artprobe.c`
  - player A11Bridge JNI table
  - skip `startReg` in player mode
  - `ClassLoaderFactory.createClassloaderNamespace` null stub
- `tools/a11-player/art/A11Bridge.java`
  - resume-cause logging
  - Settings `IContentProvider` proxy via empty `"value"` map
- `tools/a11-player/art/FakeServiceManager.java`
  - `input_method` service
- `tools/a11-player/art/libandroid_stub.c`
  - `libandroid.so` NDK helper stub
- `tools/a11-player/art/a11shell.c`
  - `A11_NO_CORE` test switch
  - publishes `/dev/shmem/a11_group_name`
- `tools/a11-player/art/a11screencap.c`
  - QNX `screen_read_display` PPM capture
- `tools/a11-player/art/run_zygote.sh`
  - `a11bridge.jar` replaces `faketest.jar`/`resttest.jar`
