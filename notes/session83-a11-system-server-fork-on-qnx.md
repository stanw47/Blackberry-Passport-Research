# Session 83 — A11 system_server fork on QNX

Date 2026-10-31. Device: Passport E538, QNX 8.0. Staging:
`/accounts/devuser/a11art`. Follows session 82 (Zygote select loop).

## Headline

With `--start-system-server`, the A11 Zygote now forks and the **real system
server runs on QNX**, reaching the resource subsystem:

```
ZYGFORK pid=85192850          (parent)
ZYGFORK pid=0                 (child)
Zygote: Accepting command socket connections
ZYGINIT: nativeZygoteInit reached
SystemServer: Timezone not set; setting to GMT.
SystemServer: Entered the Android system server!
No implementation found for long android.content.res.ApkAssets.nativeLoad(...)
    at android.app.ActivityThread.systemMain(ActivityThread.java:7421)
    at com.android.server.SystemServer.createSystemContext(SystemServer.java:699)
    at com.android.server.SystemServer.run(SystemServer.java:559)
```

So the fork, child runtime re-init, class loader, `RuntimeInit`, and
`SystemServer.main` all execute; the next dependency is Android's asset /
resource manager (`ApkAssets` / libandroidfw), not a small stub.

## What was implemented

### 1. `nativeForkSystemServer` and child runtime re-init

`libandroid_runtime` is not loaded, so the probe provides
`com.android.internal.os.Zygote.nativeForkSystemServer` itself. It calls
QNX `fork()` (resolved from `/proc/boot/libc.so.3`) and, **in the child**,
performs the two hook calls that libandroid_runtime normally makes from C++:

- `Zygote.callPostForkChildHooks()` equivalent:
  `ZygoteHooks.nativePostForkChild(token, runtime_flags, true, false, "arm")`

`token` is the current `art::Thread*`, obtained from
`JNIEnvExt::SelfOffset(4)` (`libart.so` exports
`_ZN3art9JNIEnvExt10SelfOffsetEj`).  Without this call the child aborts on
its first GC with `No region space mem map` because ART is still in zygote
heap mode.  With it, `Runtime::InitNonZygoteOrPostFork` runs and the region
space exists.

### 2. No `-Xzygote`; patch `nativePreFork`'s IsZygote check

`ZygoteHooks.preFork()` also calls `Daemons.stop()` and waits for all threads
to stop, which spins on QNX.  Both `preFork` and `postForkCommon` are
therefore nop'ed **in `Zygote.forkSystemServer`'s dex** by
`patch_zygote_fork_dex.py`.

Because `-Xzygote` triggers an unrelated ws1 resolver spin, the probe keeps
running without it and patches the `Runtime::is_zygote_` check byte load in
`ZygoteHooks_nativePreFork`:

```
libart+0x38db12  95 f8 58 00  (ldrb r0,[r5,#0x58])
             ->  01 20 00 bf  (movs r0,#1; nop)
```

(only that one check; `Runtime::PreZygoteFork` still runs normally).

### 3. Skip `performSystemServerDexOpt`

`ZygoteInit.handleSystemServerProcess` calls `performSystemServerDexOpt`,
which talks to `installd` over binder.  Without servicemanager it dies in
`BinderInternal.getContextObject`.  `patch_zygote_sysserver_dex.py` nops the
`invoke-static` (the `invoke-static` opcode test must mask the argument count:
`(unit & 0xFF) == 0x71`, not `unit == 0x0071`).

Applied in order: `gcAndFinalize` patch (session 82) ->
`framework_fork.jar` -> `framework_sys.jar`.  The in-place dex patch updates
the Adler-32 and zip CRCs but preserves the zero dex signature and stored
layout.

### 4. Native registrations added for SystemServer startup

| Class | Natives |
|---|---|
| `android.os.Process` | full set: `setThreadPriority(II/I)`, `getThreadPriority`, groups, `sendSignal*`, `getElapsedCpuTime`, `getUid/GidForName`, `readProcLines`, `setArgV0`, `setUid/Gid`, memory values, freezer |
| `android.os.MessageQueue` | condvar-backed `nativeInit/Destroy/PollOnce/Wake/IsPolling/SetFileDescriptorEvents` |
| `com.android.internal.os.RuntimeInit` | `nativeFinishInit`, `nativeSetExitWithoutCleanup` |
| `com.android.internal.os.BinderInternal` | `disableBackgroundScheduling`, `setMaxThreads`, `handleGc`, `joinThreadPool`, `getContextObject -> null`, proxy-count functions |
| `com.android.internal.os.ClassLoaderFactory` | `createClassloaderNamespace -> null` (no isolated namespace) |
| `com.android.internal.os.ZygoteInit` | `nativeZygoteInit` (logs) |
| `com.android.internal.os.Zygote` | `nativeForkSystemServer` + session-82 early-init/USAP no-ops |

### 5. Mainline boot jars

`SystemServiceRegistry` references classes that live in mainline APEX jars,
not `framework.jar`:

- `/system/apex/com.android.tethering/javalib/framework-tethering.jar`
  (`android.net.TetheringManager`)
- `/system/apex/com.android.wifi/javalib/framework-wifi.jar`
- `/system/apex/com.android.os.statsd/javalib/framework-statsd.jar`
- `/system/apex/com.android.ipsec/javalib/android.net.ipsec.ike.jar`

All appended at the end of `A11_BOOTCLASSPATH` (after the platform jars).

### 6. Property / libc fixes

- `ro.build.version.all_codenames=REL` (otherwise
  `Build.VERSION.ACTIVE_CODENAMES` indexes an empty array).
- `__gnu_strerror_r` / `strerror_r` shims: libnativehelper's `jniStrError`
  tail-branches through `__gnu_strerror_r`; the shim had no binding and the
  process spun in `ws1_resolve_slot`.  Found by patching the ws1 spin stub in
  the child to log the caller return address (`WS1CALL ... libjavacore+0x1ea53`).
- `getsockname`/`getpeername` shims, plus **ws1 slot patching**:
  libraries loaded after `interpose_pthreads()` keep the shim's trampolines in
  their GOTs, so `patch_ws1_slots()` rewrites the shim's own slot words
  (`ws1_slots[i].ptr`) to point at `liba11compat` implementations.  This
  covers late `dlopen`s without per-library GOT surgery.
- Socket functions are resolved explicitly from
  `/proc/boot/libsocket.so.3` first: `dlsym("libc.so.3", ...)` can return the
  shim's own trampoline and recurse back into the shim.

### 7. Stub `libandroid_servers.so`

The real library needs ~90 native dependencies (libbinder, libandroidfw,
graphics, HIDL).  A 1.5 KB stub with only `JNI_OnLoad` is installed at
`/accounts/devuser/a11art/libs/libandroid_servers.so`.  `JNI_OnLoad` runs with
the system server's **PathClassLoader**, so it registers
`com.android.server.SystemServer.initZygoteChildHeapProfiling()` (a no-op).
Registering that class from the probe fails: `services.jar` is not on the boot
class path in the parent.

## Reproduce

```
cd /accounts/devuser/a11art
sh run_zygote.sh zygote
```

Expect `SystemServer: Entered the Android system server!`, then the
`ApkAssets.nativeLoad` UnsatisfiedLinkError.

## Next blocker: resources / assets

`ActivityThread.systemMain()` -> `ResourcesManager` -> `ApkAssets.nativeLoad`
requires the real asset manager.  Options:

1. **Load the real `libandroid_runtime.so` + `libandroidfw.so`** and stage
   their dependency closure.  Large (libhwui/libEGL/HIDL) but gives the real
   resource stack; expected to hit unresolved bionic symbols first.
2. **Write a JNI shim over `libandroidfw`**: implement
   `ApkAssets.nativeLoad`/`nativeOpenXml`, `AssetManager2` accessors,
   `Resources` key lookups.  Needs the `AssetManager2` C++ API and a working
   `libandroidfw` (which itself is mostly self-contained: libbase, liblog,
   libziparchive, libpng, libexpat).
3. A minimal fake resource system (return defaults for booleans/strings) is
   not viable: `Resources` will dereference the returned native pointer for
   `framework-res`.

After resources, the next known cliff is **binder**: `SystemServer` creates
`ActivityManagerService`, `PackageManagerService`, etc., all of which call
`ProcessState`/`servicemanager`.  The binder resmgr still needs a pathspace
launch context (`PROCMGR_AID_PATHSPACE`) for device attach (session 81).

## Files changed

- `tools/a11-player/art/a11artprobe.c`: fork native + child post-fork
  reinit, Process/MessageQueue/RuntimeInit/BinderInternal/ClassLoaderFactory/
  ZygoteInit natives, ws1 slot patching, ws1 spin-stub diagnostics,
  `all_codenames` property, sockaddr/socket helper setup.
- `tools/a11-player/art/a11compat.c`: `__gnu_strerror_r`/`strerror_r`,
  `getsockname`/`getpeername`, explicit libsocket binding, readdir/opendir
  from session 82.
- `tools/a11-player/art/run_zygote.sh`: mainline boot jars appended.
- `tools/a11-player/art/patch_zygote_fork_dex.py`: nops
  `preFork`/`postForkCommon` and was reused for the IsZygote bypass test.
- `tools/a11-player/art/patch_zygote_sysserver_dex.py`: nops
  `performSystemServerDexOpt`.
- `tools/a11-player/art/out/jars/framework_sys.jar`: final framework.jar
  (gcAndFinalize + fork nops + dexopt nop).
- Stub `libandroid_servers.so` source:
  `tools/a11-player/art/android_servers_stub.c` (JNI_OnLoad +
  SystemServer registration).
