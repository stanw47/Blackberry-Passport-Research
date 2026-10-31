# Session 88 — A11 system_server reaches startBootstrapServices

## Headline

After the device reboot, all staging was restored and the run advanced beyond
binder setup:

```
SystemServer: Entered the Android system server!
SystemServerTiming: StartServices
SystemServerTiming: startBootstrapServices
SystemServerTiming: StartWatchdog
```

The remaining abort is on the **Watchdog thread**, on its first `const-string`
allocation. It happens only in the **post-fork system_server child**; a new
Java thread in the unforked `create` process runs `const-string`s normally.

## Post-reboot restore

The reboot rebuilt the rootfs, so `/apex` was recreated with:

```
/base/bin/__root < /accounts/devuser/a11art/mkapex2.sh
```

Everything else on `/accounts` survived: patched `framework.jar`, real
`libziparchive.so`, patched `libdexfile.so`, framework-res + lineage APKs,
`a11res.apk`, `li/lineage-platform.apk`, the probe and all staged libs.

## Binder bypass: FakeServiceManager

The real `BinderInternal.getContextObject()` aborts inside
`IPCThreadState`/BinderProxy creation, so we stopped trying to use the driver
for system_server's in-process services.

New class `FakeServiceManager` (default package) extends the real
`android.os.IServiceManager.Stub` and keeps a `HashMap<String, IBinder>`:

- `getService` / `checkService` → map lookup
- `addService(String, IBinder, boolean, int)` → map store
- `listServices(int)` → keys
- `registerForNotifications` / `unregisterForNotifications` / `isDeclared` /
  `registerClientCallback` / `tryUnregisterService` implemented

Compile trick: framework.jar holds dex, so javac was run against **minimal
stub sources** in `out/astubs/android/os/` (IBinder, IInterface, Binder,
Parcel, RemoteException, IServiceCallback, IClientCallback, IServiceManager).
Only `FakeServiceManager*.class` is dexed; the stubs are `--lib` only.

`FakeServiceManager.get()` returns `sInstance.asBinder()`. The child overrides
`BinderInternal.getContextObject` with a JNI stub (`a11_fake_ctx`) that calls
`FakeServiceManager.get()`, and leaves `joinThreadPool` as a no-op.

`run_zygote.sh` adds `faketest.jar` to the boot classpath when present.

## ARR: post-fork thread abort

Observed stack on the Watchdog thread:

```
libc abort
libart String::AllocFromModifiedUtf8
...
MterpConstString
MterpInvokeStatic
ExecuteSwitchImplCpp
```

A control test (RestTest starting a Java thread and printing strings) works in
`create` mode, so new threads themselves are fine. The failure is specific to
the forked child.

`Runtime::PreZygoteFork()` (which creates the zygote heap space and moves the
class table) is normally called by `ZygoteHooks.preFork()`, which our
framework.jar patches NOP out. Calling
`_ZN3art7Runtime13PreZygoteForkEv` directly before `qfork()` crashes in the
parent (SIGSEGV inside the GC path), so this needs a proper solution.

Likely directions:

1. Make `Heap::PreZygoteFork()` work (it does a full GC; our GC/fork support
   is unproven). Could call only the parts needed (intern table / class-table
   move) or pre-create the zygote space.
2. Avoid the early Java threads (Watchdog and SystemServerInitThreadPool) and
   see whether the main thread can bootstrap further; but other services will
   start threads too.
3. Find the exact CHECK behind the abort. GDB remote debugging is now
   configured for this (see below).

## GDB setup (works)

- Device debug server: port 8000 was already listening.
- Host: `ntoarm-gdb.exe` from BBNDK.
- Local sysroot mirror `out/gdbsysroot` with junctions to
  `out/deploy3/libs`, `out/androidlibs`, `out/syslib`, `out/stubs`, plus
  `usr/lib/ldqnx.so.2` and `libart.so`.
- Commands that work:

```
set solib-absolute-prefix <repo>/out/gdbsysroot
set solib-search-path <...>/libs;<...>/androidlibs;<...>/syslib;<...>/stubs;<...>/shim
target qnx 169.254.0.1:8000
attach <pid>
sharedlibrary
break abort
handle SIGSEGV nostop noprint pass
handle SIGBUS  nostop noprint pass
handle SIGILL  nostop noprint pass
handle SIGSYS  nostop noprint pass
handle SIGABRT stop print
continue
```

`A11_CHILD_PAUSE=1` makes the child print
`CHILDPAUSE libcbase=<base>` and sleep 180 s, giving gdb time to attach.
`A11_GDB=1` leaves SIGABRT to gdb (skips the probe's crash handler).

GDB successfully attaches, loads symbols, sets breakpoints and resumes the
child, but did not report the remote SIGABRT in the runs so far.

## Files changed

- `tools/a11-player/art/FakeServiceManager.java` — new local IServiceManager
- `tools/a11-player/art/out/astubs/` — javac-only stubs
- `tools/a11-player/art/out/faketest.jar` — dex (classes.dex only)
- `tools/a11-player/art/run_zygote.sh` — faketest.jar on boot classpath
- `tools/a11-player/art/a11artprobe.c` — `a11_fake_ctx`, child BinderInternal
  override, `A11_CHILD_PAUSE` with libc base, `A11_GDB`, wide crash dump,
  optional Runtime::PreZygoteFork experiment (reverted)
- `tools/a11-player/art/a11compat.c` — post-fork TLS key recreation while
  preserving the main thread's block; binder open/ioctl/mmap emulation
- `tools/a11-player/art/out/gdbsysroot` — local debug sysroot mirror

## Repro

```
cd /accounts/devuser/a11art
A11_REG_ASSETS=1 sh run_zygote.sh zygote
```

Expect `SystemServerTiming: startBootstrapServices` then the Watchdog-thread
abort (`SAFE sig=6 ... libc+00047668`).

## Next

1. Determine why the forked child's `const-string` allocation aborts. Compare
   the child heap state with a `create`-mode thread; instrument
   `Heap::AllocObject` / `String::Alloc` return paths.
2. Prefer a correct zygote-space setup (`PreZygoteFork`) if the GC path can be
   made to work; otherwise identify and satisfy the specific allocation
   invariant.
3. Once threads can allocate, continue `startBootstrapServices` (Installer,
   ActivityManagerService, PowerManagerService, …) with the fake
   ServiceManager.
