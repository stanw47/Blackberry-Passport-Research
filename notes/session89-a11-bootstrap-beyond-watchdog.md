# Session 89 — A11 bootstrap gets past Watchdog, AMS, PowerManager

## Headline

The Watchdog abort is fixed. `system_server` now runs:

```
InitBeforeStartServices
Entered the Android system server!
startBootstrapServices
  StartWatchdog
  StartFileIntegrityService
  StartInstaller
  StartActivityManager
  StartDataLoaderManagerService
  StartIncrementalService
  StartPowerManager
  StartThermalManager
  StartRecoverySystemService
```

The next hard blocker is `installd`: `Installer` retries
`/dev/socket/installd` forever, which PackageManagerService waits on.

## Root cause of the Watchdog abort: Parcel + getrlimit ABI mismatch

`Watchdog` created its binder `IPCThreadState`, whose two `Parcel` objects
called `getrlimit(RLIMIT_NOFILE, &rlim)`. bionic's 32-bit `struct rlimit` is
8 bytes (32-bit `rlim_t`); QNX's is 16 bytes (64-bit `rlim_t`). QNX wrote the
extra eight bytes over `Parcel::Parcel()`'s stack canary → real
`*** stack smashing detected ***`.

Fix in `a11compat.c`:

- `a11_getrlimit` / `a11_setrlimit` use a 16-byte local QNX struct and copy
  two 32-bit values back, mapping bionic resource numbers to QNX ones
  (notably `RLIMIT_NOFILE` 7 → 5).
- Interposed through the GOT/slot tables (`getrlimit`, `setrlimit`).

## QNX fork() reverts clean file-backed code pages

Verified with `HOOKCHK`: after fork the child saw `chk=e92d40f0
abort=e59f30c4` — the original libc instructions — although the parent had
trampolines installed. Every in-memory code patch must be re-applied in the
child.

`reapply_code_patches()` in `a11artprobe.c` runs at the start of
`zyg_child_post_fork` and redoes: stack-check/abort hooks, Runtime::Abort,
FaultManager, sentinel/init-from-image/root-clinit patches,
`ScopedThreadStateChange` no-op, unwind exidx, QNX slots, FIPS selftest,
and re-scans GOTs with `a11_interpose_loaded()`.

## uname: Linux, not QNX

`java.nio.file.FileSystems$DefaultFileSystemHolder` asserts
`Platform not recognized` unless `os.name` is Linux. `uname` had the same
ABI problem (bionic 6×65 bytes vs QNX 5×257) and would also have smashed the
caller's stack. `a11_uname` fills a bionic-layout struct with
`sysname=Linux`, `machine=armv7l`, etc. This fixed libcore's filesystem
provider.

## Conscrypt / StatsLog

- `FileIntegrityService` needs Conscrypt. `libjavacrypto.so` and `libssl.so`
  were extracted from `/system/apex/com.android.conscrypt/lib/` and their
  Android packed relocations converted with `fix_android_relocs.py`
  (QNX applies neither `DT_ANDROID_REL` nor `DT_ANDROID_RELR`). Deployed in
  `/accounts/devuser/a11art/libs/`; the staged converted `libcrypto.so`
  satisfies them.
- `System.loadLibrary("javacrypto")` resolves through the interposed
  `android_dlopen_ext` → QNX `dlopen`; library search uses
  `LD_LIBRARY_PATH`.
- `libstats_jni.so` (statsd APEX) was missing. Without it `Log.wtf()` →
  `RuntimeInit.wtf` → `handleEarlySystemWtf` → `StatsLog` throws
  `NoClassDefFoundError`, which propagated out of `SystemConfig` and killed
  AMS. Deployed converted `libstats_jni.so`.

## HwBinder / Watchdog HAL pids

`register_android_os_HidlSupport` does not register `android.os.HwBinder`.
Added registrations for `HwBinder`, `HwBlob`, `HwParcel`,
`HwRemoteBinder`, `HidlMemory`.

There is no hwservicemanager, so the Watchdog's `getInterestingHalPids()`
threw `NoSuchElementException` (it only catches `RemoteException`).
Override the native `HwBinder.getService(String,String,boolean)` in the
child to throw `android.os.RemoteException` — the Watchdog catches it and
continues with an empty HAL pid list. Also stubbed
`Process.getPidsForCommands` to null to avoid a separate native Vector
crash in the same path.

## eventfd / epoll / clock_gettime

QNX has no `eventfd` and no `epoll`. libutils `Looper` spins in the WS1
shim's `__ws1_unimplemented` for both.

- `a11_eventfd` emulates the fd with a QNX pipe: the caller gets the read
  end, a private table maps it to the write end, and `a11_write` redirects
  writes there. `a11_read` reads one 8-byte counter. `a11_close` reclaims
  both.
- `a11_epoll_create1/ctl/wait/pwait` implement level-triggered epoll over
  QNX `poll()`. Epoll handles are virtual (0x7e000000+n), avoiding fd
  exhaustion; `a11_close` recycles slots. `A11_MAX_EPOLL` is 64.
- `a11_clock_gettime` maps bionic clock IDs to QNX:
  `MONOTONIC 1→2`, `PROCESS 2→3`, `THREAD 3→4`, `RAW/COARSE/BOOTTIME→2`,
  `REALTIME_COARSE→0`. Fixes the repeated
  `clock_gettime(CLOCK_BOOTTIME) failed: Invalid argument`.
- `__strncpy_chk2` (used by libicuuc's `ures_getLocaleByType`) implemented
  and interposed; its absence was spinning the main thread in the WS1
  fallback.

## SystemServer natives without the real libandroid_servers

The real `libandroid_servers.so` is a 551 KB monolith with ~80 DT_NEEDED
libraries and does not load on QNX ("Shared objects still referenced").
Instead `out/andservers/lowmem.c` builds a tiny library with the same
SONAME exporting only the JNI symbols SystemServer needs:

- `LowMemDetector.init()` → -1 (feature unavailable)
- `BatteryStatsService.getRailEnergyPowerStats` → no-op
- `BatteryStatsService.nativeWaitWakeup` → -1 (thread exits cleanly)
- `SystemServer.initZygoteChildHeapProfiling`, `startSensorService`,
  `startHidlServices`, `spawnFdLeakCheckThread` → no-op
- `SystemServer.startIncrementalService` → -1,
  `setIncrementalServiceSystemReady` → no-op
- `PowerManagerService.nativeInit/AcquireSuspendBlocker/
  ReleaseSuspendBlocker/SetInteractive/SetAutoSuspend/SendPowerHint/
  SetFeature` → no-op
- `KernelCpuUidBpfMapReader...getDataDimensions` → null (the symbol is not
  reachable through the services class loader, so the warning persists, but
  it is non-fatal)

## FileObserver

`FileObserver$ObserverThread` natives are registered directly in the child:
`init()` → -1, `startWatching(I[Ljava/lang/String;I[I)V` → no-op,
`stopWatching(I[I)V` → no-op, `observe(I)V` → no-op. The real registration
function hangs on QNX, so this inert set is used instead.

## Native registration list (child)

21 libandroid_runtime registrations now run at child start: AssetManager,
ApkAssets, Configuration, StringBlock, Log, EventLog, Binder, Debug,
SystemClock, LocalSocketImpl, Process, MessageQueue, Trace, Parcel,
HidlSupport, HwBinder, HwBlob, HwParcel, HwRemoteBinder, HidlMemory,
XmlBlock.

`XmlBlock` is special: `dlsym` does not return its registration function
(only the original symbol set resolves), so the function is called at
`register_android_content_AssetManager + (0x686e8 - 0xbf824)`. The
`FileObserver` registration was dropped for the same reason.

## Device staging additions

- `/accounts/devuser/a11art/libs/libjavacrypto.so` (converted)
- `/accounts/devuser/a11art/libs/libssl.so` (converted)
- `/accounts/devuser/a11art/libs/libstats_jni.so` (converted)
- `/accounts/devuser/a11art/libs/libandroid_servers.so` (tiny JNI set)
- `libcrypto.so` / `libc++` remain the already-converted staged versions

## Files changed

- `tools/a11-player/art/a11compat.c` — getrlimit/setrlimit, uname,
  eventfd, epoll, close, clock_gettime, `__strncpy_chk2`, stack-check hook,
  abort hook
- `tools/a11-player/art/a11artprobe.c` — child patch re-application,
  expanded native registrations, HwBinder/Process/FileObserver overrides,
  WS1-unimplemented hook, child dump helper, XmlBlock offset call
- `tools/a11-player/art/out/conscrypt/` — extracted/converted Conscrypt libs
- `tools/a11-player/art/out/stats/` — extracted/converted stats JNI
- `tools/a11-player/art/out/andservers/lowmem.c` — tiny libandroid_servers

## Repro

```
cd /accounts/devuser/a11art
A11_REG_ASSETS=1 sh run_zygote.sh zygote
```

Expect the bootstrap sequence above and then the installer retry loop.

## Next

1. Provide a minimal `installd` (or a Java-side `InstallerConnection` stub)
   so PackageManagerService can proceed.
2. Or skip PackageManagerService for the bring-up and continue with the
   other bootstrap services.
3. Keep fixing `No implementation found` natives as they appear (and note
   that new symbols may need the base+offset call because the WS1 `dlsym`
   path only resolves the original set).

## Installd attempt (not yet effective)

A minimal fake installd was added:

- `installd_server_thread` in `a11artprobe.c` listens on
  `/accounts/devuser/a11art/installd.sock` and answers every command with
  status 0 and an empty string.
- `a11_connect`/`a11_bind` map Linux abstract sockets (`\0name`) and any
  path containing `installd` to that socket.

Result: the server listens, but the A11 `Installer` never calls
`a11_connect` (`CONNECTANY`/`CONNECTMAP` stay at zero), even though the WS1
shim's `connect`/`__connect` slots are patched to `a11_connect`. Its native
`LocalSocketImpl.connectLocal` therefore bypasses both the shim slot and the
GOT interposer. The probe's own `accept` also resolves to the WS1
`__ws1_unimplemented` stub.

Next for installd: hook libcore's `LocalSocketImpl` native or its
`connect` call at the libjavacore level, or make `Installer`/`InstallerConnection`
not require the socket.
