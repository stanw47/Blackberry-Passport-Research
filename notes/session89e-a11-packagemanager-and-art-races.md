# Session 89e — PackageManager parses the real framework; ART class-linker race

## Headline

`PackageManagerService` now gets all the way through framework parsing,
certificate collection, installer discovery, shared-library discovery,
permission-controller discovery and app-data preparation.  The bootstrap
still dies, but now inside ART:

```
ART-FATAL: Check failed: ClassStatus::kNotReady == klass->GetStatus()
           (ClassStatus::kNotReady=NotReady, klass->GetStatus()=Resolving)
```

This note records every fix that got us here and the remaining ART problem.

## Framework package parsing

Three separate problems had to be fixed before `framework-res.apk` parsed.

### 1. resources.arsc alignment (R+ rule)

`ParsingPackageUtils` rejected both the stub and the original APK with:

```
Targeting R+ (version 30 and above) requires the resources.arsc of
installed APKs to be stored uncompressed and aligned on a 4-byte boundary
```

- stub APK: `resources.arsc` stored but at file offset 519 (519 % 4 == 3)
- real 10 MB APK: also unaligned
- `out/framework-res.apk` (41,872,128 bytes) is the same package with
  `resources.arsc` stored and 4-byte aligned; it also verifies against the
  AOSP platform certificate (`CN=Android, O=Android`).

Deployed that aligned APK as both:

```
/accounts/devuser/a11art/res/framework-res.apk
/accounts/devuser/a11art/root/framework/framework-res.apk
/accounts/devuser/a11art/a11res.apk -> res/framework-res.apk
```

(Note: `out/framework-res.apk` was already produced in an earlier session.)

### 2. APK Signature Scheme v4

Cert collection failed with:

```
Failed to collect certificates ... using APK Signature Scheme v4
Caused by: SecurityException: v4 signature version 0 is not supported
```

`ApkSignatureSchemeV4Verifier.extractCertificates()` starts with:

```java
byte[] signatureBytes = IncrementalManager.unsafeGetFileSignature(path);
if (signatureBytes == null || signatureBytes.length == 0)
    throw new SignatureNotFoundException(...);
```

The incremental JNI returned non-null junk here, so v4 was attempted instead
of falling back to the (valid) v2/v3 signature.  Fixed by overriding
`android.os.incremental.IncrementalManager.nativeUnsafeGetFileSignature`
with a stub returning `null` after the real registration.

### 3. Missing registrations

- Fixed `syms[]`: the table was declared `syms[20]` but initialized with 23
  entries (out-of-bounds reads).  Now `syms[]` + `nsyms`.
- Added `register_android_os_incremental_IncrementalManager`
  (fallback offset `AssetManager - 0x12a8`).
- Added `register_com_android_internal_content_NativeLibraryHelper`
  (fallback offset `AssetManager - 0x52b9c`).

## Required system packages staged from F:\a11\system.img

`PackageManagerService` enforces several "exactly one" rules.  All were
satisfied by extracting the original APKs (they are aligned and signed):

| Requirement | APK | Deployed path |
|---|---|---|
| installer | `/system/priv-app/PackageInstaller/PackageInstaller.apk` | `root/priv-app/PackageInstaller/` |
| services extension (`android.ext.services`, from `config_servicesExtensionPackage`) | `/system/apex/com.android.extservices/priv-app/ExtServices/ExtServices.apk` | `root/priv-app/ExtServices/` |
| shared library `android.ext.shared` | `/system/app/ExtShared/ExtShared.apk` | `root/app/ExtShared/` |
| permissions manager | `/system/apex/com.android.permission/priv-app/PermissionController/PermissionController.apk` | `root/priv-app/PermissionController/` |

Also created:

```
root/data/system/package_cache
root/data/system/users
```

and added `Java_com_android_server_pm_PackageManagerService_isDebuggable`
(returns 0) to the tiny `libandroid_servers.so`.

## In-process ServiceManager fixes

### FakeInstalldBinder reply header

`Installer.fixupAppData` reported `Unknown exception code: 512`.  The fake
binder wrote a 512-byte zero **byte array** first, so AIDL read the array
length (512) as the exception code.  The reply must start with the AIDL
exception header `writeInt(0)`.  FakeInstalldBinder now writes 64 zero ints.

### Deferred binders for `activity` and `package`

`ActivityManager.getService()` and `AppGlobals.getPackageManager()` cache
their binder in a `Singleton`.  If the lookup happens before the service is
registered, the singleton caches **null** forever and later calls throw NPE
(`IActivityManager.checkComponentPermission`,
`IPackageManager.checkUidPermission`).

`DeferredBinder` is registered at startup for `activity` and `package`:

- it returns null `queryLocalInterface` so AIDL treats it as remote
- `onTransact` forwards to the real service as soon as it is registered
- before that it answers with a zero-filled reply (exception code 0)

`permissionmgr` is deliberately **not** deferred: `PermissionManagerService.
create()` casts the binder to `PermissionManagerService` and must see null
first so it can construct the real service.

## Parallel package parsing

ART hit a duplicate-class race between package-parsing threads.  To narrow
it down, `services.jar` was patched:

- `ParallelPackageParser.makeExecutorService`: `const/4 v0, #4` -> `#1`
  (bytes `12 40` -> `12 10` at dex file offset `0x3270a4` in
  `classes2.dex`)
- dex SHA-1 and Adler-32 checksum recomputed, jar repacked.

Deployed as `/accounts/devuser/a11art/services.jar`; original kept on device
as `services.orig.jar`.  The race still happens, so the parallel parser is
not the (only) source.

## Remaining blocker: ART class-linker race

The fatal happens shortly after:

```
PackageManager: Deferred reconcileAppsData finished 1 packages
Explicit concurrent copying GC freed ...
Check failed: ClassStatus::kNotReady == klass->GetStatus()
```

- Stack points at `ClassLinker::SetupClass` (which checks
  `klass->GetStatus() == kNotReady` before filling in the class).
- A competing path crashed once in
  `Monitor::TryLock <- Monitor::Lock <- ClassLinker::SetupClass` with a bad
  monitor pointer, i.e. the same duplicate-definition window.

Experiments (all reverted):

1. `sysconf(_SC_NPROCESSORS_*) = 1` so `SystemServerInitThreadPool` is
   single-threaded — no change to the class race, introduced a monitor crash.
2. An entry trampoline for `ClassLinker::DefineClass` (recursive global
   lock) — installed correctly (`DCLOCK: entry=... body=...`) but the first
   GC then crashed in `Runtime::VisitConstantRoots` with a corrupt root,
   so it was disabled again.

These point at the underlying threading/monitor emulation rather than at
PMS logic:

- bionic pthread mutex/cond/rwlock/once objects are emulated with a side
  table in `a11compat.c`; QNX primitives are 8-48 bytes vs bionic's 4.
- ART `Monitor` uses raw futex syscalls, emulated over per-bucket QNX
  condition variables.
- `a11_after_fork()` resets all emulated mutexes/conds.

Next diagnostics worth doing:

1. Make `a11_runtime_abort` dump the stack (or pause for gdb) so the class
   descriptor being defined when `SetupClass` trips can be read.
2. Check whether `Monitor::TryLock`'s bad pointer is a stale Monitor from
   `MonitorPool` (heap/monitor corruption) or a forged pointer from the
   duplicate class object.
3. Instrument `ClassLinker::SetupClass` at its CHECK site to print the
   `klass` pointer and its dex type index.
4. Consider whether the boot image (`A11_IMAGE` is still set) is causing
   a class to exist both in the image and in a re-defined dex; the no-image
   path currently fails at `JNI_CreateJavaVM` ("Could not initialize from
   image" then -1), so it needs separate work before it can be compared.

## Device state

- probe stopped
- `/apex` intact, boot image path unchanged
- staged apps under `root/priv-app` and `root/app`
- aligned `framework-res.apk` at `root/framework` and `res`
- patched `services.jar` deployed (backup `services.orig.jar`)
- `run_zygote.sh` restored to `A11_IMAGE=/apex/com.android.art/javalib/boot.art`

## Final observation before checkpoint

The Monitor crash is deterministic across runs:

```
SAFE sig=11 pc=<libart>+00374c80 lr=<libart>+00373b8d
r4 = self, r6 = 0x3206c610 (Monitor*), fault at r6+0x24 = 0x3206c634
Monitor::TryLock <- Monitor::Lock <- ClassLinker::SetupClass
```

The Monitor pointer `0x3206c610` is identical in every run, so it is not
random heap corruption — it is a deterministic value being treated as a
`Monitor*`.  In the same boot the class-status CHECK also fires from
`SetupClass`; both point at the class-definition/object-lock path.

Two candidate explanations to test next:

1. `ObjectLock` obtains a lock word / monitor value from the class object
   and, because of the emulated TLS read barrier or the missing boot-image
   class state, the value is the thin-lock id or an object pointer rather
   than a `Monitor*`.
2. `MonitorPool::CreateMonitor` returns memory inside a lazily-committed
   region and `Monitor::TryLock` faults on the uncommitted page.

The device was left with the last good configuration: boot image enabled,
aligned framework APK, staged apps, patched services.jar backup present,
probe stopped.
