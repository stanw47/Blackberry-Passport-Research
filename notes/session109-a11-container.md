# Session 109 - standalone A11 container (not a 4.3 graft)

## Deliverable

The player is now an **A11 system packaged in the stock `sys.android`
container shape**, not a 4.3 tree with an A11 init dropped in.

The 4.3 app is the blueprint for the QNX-side container only:

| piece | source | role |
|---|---|---|
| `native/sbin/android_launcher` | stock 4.3 | QNX entry point; sets app env and execs `system/bin/init` |
| `native/scripts/*` | stock 4.3 | QNX lifecycle helpers; the installer requires `restart-android-core.sh` to exist |
| `native/scripts/restart-android-core-wrapper.sh` | A11 | no-op stub; `a11init` owns core startup |
| `native/images`, `blackberry-tablet.xml`, `default.cfg`, `version.txt` | stock 4.3 | app metadata/icon/splash |
| `native/system/bin/init` | A11 | new 14,392-byte QNX ELF `a11init` |
| `native/system/a11/*` | A11 | full ART 11 runtime: probe, dispd, libart, boot images, framework jars, A11 libs |
| `native/system/a11/root/*` | A11 | A11 `/system` equivalent: `framework-res.apk`, fonts, i18n, tzdata, permissions |
| `native/system/a11/root/app/*` | A11 | A11Home + mapprobe APKs used by `A11Bridge` |

No 4.3 runtime binary, jar or lib is copied into the result.  The signed BAR
contains no `app_process` and no 4.3 `libandroid_runtime.so`.

## Runtime paths

`a11init` derives everything from the installed app path:

```
APP_ROOT /apps/sys.android.gYABgKAOw1czN6neiAT72SGO.ns/native
A11_HOME APP_ROOT/system/a11
A11_RUN   /accounts/1000/appdata/sys.android.../data/run
ANDROID_ROOT A11_HOME/root
ANDROID_DATA appdata/.../data
```

`a11compat` and `a11artprobe` were refactored to resolve the A11 home and
mutable run directory at runtime (`A11_HOME`, `A11_RUN`) instead of hardcoding
`/accounts/devuser/a11art`.  The old path is only a fallback.

`A11Bridge` (the bridge dex in `faketest.jar`) still hardcodes:

```
/accounts/devuser/a11art/root/framework/framework-res.apk
/accounts/devuser/a11art/root/app/index.txt
/accounts/devuser/a11art/a11helper.jar
/accounts/devuser/a11art/homescreen.ppm
```

The launch setup therefore creates a small writable shim:

```
/accounts/devuser/a11art -> /var/rootdata/a11art
/var/rootdata/a11art/root -> APP/native/system/a11/root
/var/rootdata/a11art/a11helper.jar -> APP/native/system/a11/a11helper.jar
```

`/var/rootdata` is `noexec`, which is fine: only jars/APKs/data are read
through this path.  Native binaries are exec'd from the read-only app tree.

## Build

`tools/a11-player/art/build_a11_container.py` builds the tree and signer
`sign_bar.py` signs it with the P-521 container key.

Evidence (final build):

```
signed bar: C:\...\sys.android.a11.container.signed.bar
size: 189,556,556 bytes
manifest assets: 1025
native/system/bin/init                 14,392  sha256 58442703684b...
native/system/a11/a11artprobe         167,968  sha256 63c49058da03...
native/system/a11/shim/liba11compat.so 102,548 sha256 a9149083736e...
native/system/a11/faketest.jar         64,399  sha256 067f1d9c5fc4...
native/system/a11/a11helper.jar           730  sha256 5ce97b87e398...
native/system/a11/root/app/mapprobe/mapprobe.apk 8,631
native/system/a11/root/framework/framework-res.apk 41,872,128
native/scripts/restart-android-core.sh  2,404
native/scripts/restart-android-core-wrapper.sh 71 (A11 no-op)
```

The `Package-Author-Certificate-Hash` is the SHA-512 of our signing
certificate's TBS (`Uol5tZ6B9E4...`), matching the stock v1.5 manifest rule.

Final artifact (also copied into the repo `out/` tree):

```
tools/a11-player/art/out/sys.android.a11.container.signed.bar  (full)
189,556,556 bytes
SHA-256 FEF90C387D9A5BA1917318DA0495E9EFCEAF15A0052E0C962FD64806E2BF0661
SHA-1   D0A6D260B8030BB95988E9F495557E616B51C476
zip integrity: OK
CMS RDK.EC over RDK.SF: Verification successful

tools/a11-player/art/out/sys.android.a11.container.lean.bar  (first install)
106,078,721 bytes, 541 assets
SHA-256 55A6A67B650BDEC5DC08824B4BDB96A76BA2281104C345B2BD7D9C7B666D9D6E
```

The lean variant trims CJK/emoji fonts (Roboto + DroidSansMono +
NotoSansSymbols remain) and drops later copies of duplicate sonames from
`androidlibs`/`syslib`/`servlibs`; the LD_LIBRARY_PATH order already shadowed
them.  The three libraries the probe opens by absolute path
(`androidlibs/libandroid_runtime.so`, `libhwui.so`, `libsqlite.so`) are kept.

## Runtime assets

- `faketest.jar` is the A11Bridge dex.  It must be on the ART boot class
  path; without it `FindClass("A11Bridge")` fails and the player sleeps.
- `a11helper.jar` is loaded by A11Bridge from the legacy home.
- `root/app/index.txt` is rewritten to the installed mapprobe APK path:
  `com.example.mapprobe|com.example.mapprobe.MainActivity|/apps/.../mapprobe.apk`.
- `root/framework/framework-res.apk` is the A11 41.9 MB resource package.

## Deploy/launch state

`/accounts/devuser/a11.container8.bar` installed successfully on
2026-11-15 14:54:47:

```
progress::100
result::success
actual_app_version::11.0.0.0
actual_dname::sys.android.gYABgKAOw1czN6neiAT72SGO.ns
native/system/bin/init          14,392
native/system/a11/a11artprobe  167,968
```

The correct launch command is documented by the AutoRoot install script
(`/var/rootdata/install.sh`):

```
qwaitfor /pps/services/launcher/control 60
print "msg::start\ndat::<ANDROID_PLAYER>,ORIENTATION=0\nid::blah" \
    > /pps/services/launcher/control
```

The launcher process (`/base/sbin/launcher`) was killed during launch
experimentation and did not respawn (AutoRoot had terminated `emalauncher`
at boot).  `on -d` refuses the app binary (`Operation not permitted`), and
navigator's `launchDname`/`launch`/`invoke` are not valid commands
(`invalid command` in `slog2info`).  A reboot restores the launcher/UI and
should let AutoRoot's `wait_android_start` send `msg::start` for the
installed A11 container.  The Passport needs to be unlocked/awake for the
post-reboot check.

The earlier 189 MB full BAR and the 106 MB lean BAR are preserved in the
repo `out/` tree.  The uploaded/installed lean BAR is
`a11.container8.bar` (106,372,800 bytes, 543 assets).

After the 2026-11-15 16:4x reboot, devuser SSH is up and the launcher
control object was recreated (`/pps/services/launcher/control`, 16:42), but
the A11 init/probe did not auto-start (`/tmp/a11_init.log` absent).  The
root channel is not active: `/base/bin/__root` returns `Operation not
permitted` and `g_nto` hangs.  The launch script is staged at
`/accounts/devuser/launch_a11_start.sh`; run it as root/g_nto once AutoRoot
is activated:

```
cat /accounts/devuser/launch_a11_start.sh | sh
```

It sends the stock `msg::start` with `dat::<dname>,ORIENTATION=0` and then
dumps `a11_init.log`, `zy_boot.txt`, and the resume/abort counts.

## A11 activity and frame milestone (2026-11-15 18:40)

The manual runtime is now past the binder crash.  The key fixes:

- `load_maps_key()` streams `/proc/self/mappings` and captures the high-address
  modules (`libandroid_runtime`, `libhwui`, `libutils`, `libbinder`, ...) that
  the 20 MB `load_maps()` buffer was missing.  Without the libandroid_runtime
  GOT pass, QNX `pthread_mutex_init` corrupts `JavaBBinderHolder`'s 4-byte
  `android::Mutex`, and `runMain` SIGSEGVs in `RefBase::attemptIncStrong`
  (`libutils+0xbb34`, from `libandroid_runtime+0xc4ff5` /
  `ibinderForJavaObject`).
- SQLite JNI registration is skipped unless `A11_SQLITE_REG=1`
  (libsqlite's bionic/QNX TLS canary aborts `sqlite3_initialize`).
- `shim/libandroid.so` must be the 1,964-byte AHardwareBuffer stub from
  `out/libandroid.so`; without it libhwui aborts
  ("Failed to find required symbol AHardwareBuffer_fromHardwareBuffer").
- The mapprobe port is driven through the A11Bridge URI handoff:
  `echo android://com.example.mapprobe?... > /dev/shmem/a11_launch_uri`.
  Writing it as `__apps` produced:

```text
A11BRIDGE DIRECTLAUNCH handleResumeActivity ok
handleResumeActivity ok = 1
ABORTHOOK = 0
```

`a11dispd` served `1440x1440 seq=1` frames.  A framecap PPM was captured at
`/tmp/a11frame.ppm.tmp` (6,220,817 bytes; the patched binary's final rename
target was still the non-writable `/accounts/devuser` path).  The frame is
mostly white with an 883x77 gray element at `(6,25)`; converted to
`a11frame.png` and previewed.

Still missing for the BB10 system path: the stock installer/shell contract
(Telegram "Processing", Amazon 80% close), the `launcher_patcher`, and a
running system launcher.  The A11 runtime itself now launches an activity
and renders a frame.
