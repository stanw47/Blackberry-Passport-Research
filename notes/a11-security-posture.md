# A11-on-QNX security posture (working note)

Status: bring-up only.  This is a threat model, an inventory of the
intentional security downgrades in the current build, and the test plan that
must pass before anything is shared.  Nothing here is a claim that the
runtime is safe.

## 1. Threat model

Current assumption: **one trusted operator, one local device, no untrusted
apps.**  The runtime is a research vehicle that executes a LineageOS 18.1
framework on QNX.  It runs as the QNX `devuser`, inside a directory that
`devuser` can write.

Questions to answer before widening that assumption:

- Will it run third-party APKs?  If yes, the Android app sandbox must be
  real: per-app UIDs, SELinux, a working `installd`, and a zygote that
  spawns isolated processes.
- Is the QNX side a boundary?  Today an Android compromise is a `devuser`
  compromise.  What can `devuser` reach on this device (user data, media,
  network, other accounts)?
- Is the device on a network?  The bring-up currently has no netd, no
  keystore, and no SELinux, so a network-facing runtime is out of scope
  until those exist.
- Is distribution intended?  If artifacts are published, the patched
  `services.jar`, staged APKs and the shim are part of the supply chain and
  need reproducible builds and hashes.

## 2. Intentional weakenings in the current build

These are bring-up hacks, not accepted designs.  Each one must be either
removed, gated behind a debug build, or documented as a hard limitation.

| Area | What the build does now | Risk if exposed |
|---|---|---|
| Identity | `a11_getuid()`/`a11_geteuid()` return 1000 (`SYSTEM_UID`), synthetic `system` passwd entry | Every Android permission check sees system; any app process sharing the shim would be treated as system. |
| SELinux | `libselinux` is a stub; `register_android_os_SELinux` makes the Java side report no policy | No MAC, no per-domain separation, no `file_contexts`. |
| Package signatures | `services.jar` patched and re-signed by hand; IncrementalManager signature check bypassed; PackageManager paths stubbed | Install-time verification is not trustworthy; a tampered jar looks valid. |
| Binder | In-process `FakeServiceManager`, `DeferredBinder`, HwBinder throws `no hwservicemanager`; `/dev/binder` replaced by `/dev/null` on the test path | No cross-process isolation or SELinux binder checks.  Intended at this stage. |
| installd | `FakeInstalldBinder` returns zero-filled AIDL replies | Dexopt/profile/data-dir operations are fake; do not treat installed apps as validated. |
| Storage | `/data` and `/system` mapped into `/accounts/devuser/a11art/root`; no encryption | Data is plain `devuser` files.  `a11_map_system_path()` concatenates prefixes without canonicalisation, so a path like `/data/../../x` resolves outside the staged root. |
| Randomness | `getrandom` first uses `/dev/urandom`, then falls back to an xorshift PRNG | The fallback is **not cryptographic**.  It must fail closed instead. |
| C++ delete | `_ZdlPv`/`_ZdaPv` are no-ops (`a11__ZdlPv`) to dodge a broken lazy-binding slot | Unbounded leaks; a DoS vector over time.  Temporary only. |
| Signal handling | The probe owns SIGSEGV/SIGBUS/SIGILL/SIGSYS and emulates TLS accesses from faulting instructions | The emulator must only accept genuine bionic TLS patterns; a crafted fault could otherwise become a silent read/write.  The `<0x1000` fallback is already restricted to the `off==0x1c` self slot. |
| Surface/graphics | All 88 SurfaceControl/Transaction natives are stubs; display fakes return synthetic objects | No real compositor; synthetic handles must never be accepted from untrusted input. |
| Staged apps | SettingsProvider, Shell, LineageSettingsProvider, PackageInstaller, ExtShared/ExtServices, PermissionController come from one `system.img` | Provenance is one image; no hash pinning or reproducible staging. |
| POR | No keystore, no gatekeeper, no biometrics, no user unlock | Credentials and app private keys are not protected. |

## 3. High-priority audits (before any sharing)

1. **Path traversal in `a11_map_system_path`** — canonicalise, reject `..`,
   and verify that the resolved path stays under `$ANDROID_ROOT` /
   `$ANDROID_DATA`.  Fuzz it with `..`, symlinks, absolute paths and long
   names.
2. **UID spoofing scope** — `a11_getuid` is global.  Confirm no path lets an
   app process inherit it once app spawning exists, and consider moving the
   spoof into `system_server` only.
3. **`getrandom` fallback** — remove or make it abort; never let crypto use
   the xorshift path.  Test with `/dev/urandom` unavailable.
4. **Delete interposition** — instrument to count leaks and to find the
   original bad `sp<>`; replace the no-op with a checked delete once the
   fake object lifetimes are understood.
5. **TLS fault emulator** — enumerate the accepted instruction patterns and
   add a strict allow-list plus an audit log; fuzz with arbitrary faulting
   PCs/registers.
6. **Patched jars** — move every binary patch into a reproducible script
   that takes the upstream image as input and emits hashes.  Pin the
   framework/services APK hashes.
7. **Ashmem shim** — `/dev/shmem` objects are 0600 and unlinked after open,
   but verify no leftover names, no size confusion, and no `mmap` beyond the
   ftruncate size.
8. **Stub JNI tables** — every generated stub (libandroid_servers,
   SurfaceControl, SensorManager) must be debug-only and must fail closed
   for security-relevant calls (e.g. never report "feature present").

## 4. Stress / robustness plan

- **Boot matrix:** 50 cold boots; verify no nondeterministic failures
  (we have already seen a flaky mutex hang at "Entered the Android system
  server").
- **Soak:** 72 h uptime with the framework idle; watch RSS and file
  descriptors (the delete no-op makes leaks expected — measure them).
- **Resource pressure:** low `/dev/shmem`, low disk on the staged root,
  large `resources.arsc`, large dex, many packages.
- **Binder fuzzing:** malformed parcels into the fake service manager and
  DeferredBinder; zero/oversized sizes; transaction IDs out of range.
- **Dex/jar fuzzing:** malformed APKs through PMS (the parser is the
  classic attack surface) with the signature check still in place;
  separately with checks disabled to see what code paths can be reached.
- **JNI fuzzing:** the generated stubs are trivial, but the real JNI we
  enabled (SQLite, input, graphics registration) should be exercised with
  malformed Java objects where feasible.
- **Watchdog/DoS:** confirm the watchdog cannot be used to kill the system
  from an app, and that the main thread cannot be wedged by a fake binder
  reply (the SensorManager hang was exactly this class of bug).
- **ABI fuzzers:** the pthread/mutex and struct-layout shims are a rich
  source of memory corruption; run the unit tests under ASan/Valgrind where
  the toolchain permits, otherwise add canaries to every converted struct.

## 5. Exit criteria for "safe enough to share"

At minimum:

- No global UID spoof in any process that can run third-party code.
- SELinux enforcing, or an explicit "no untrusted apps" build with binder
  and package installation disabled.
- Real `installd`, keystore and per-user encryption, or those features
  documented as absent and the device kept offline.
- Reproducible artifacts: every patched jar, stub and staged APK has a
  hash and a build script; the upstream image is pinned.
- `getrandom` fails closed; no non-cryptographic fallback.
- Fuzz campaigns for PMS dex parsing, binder parcels and the path mapper
  have run with no high-severity findings, or findings are triaged and
  fixed.
- A 72 h soak and a 50-boot matrix pass with no unexplained watchdog kills.

Until then: treat the runtime as **development-only, offline, no untrusted
APKs**, and say so wherever the project is described.
