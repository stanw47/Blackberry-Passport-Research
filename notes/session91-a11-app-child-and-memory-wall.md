# Session 91 — A11 app children run `ActivityThread`; memory wall remains

Date 2026-11-02 (continues session 90). Device: Passport E538, QNX 8.0.

## 1. The real `nativeForkAndSpecialize` signature

The framework.jar on the device does **not** use the A11-release signature.
`dexdump` on `framework.jar!classes3.dex` gives:

```
(II[II[[IILjava/lang/String;Ljava/lang/String;[I[IZLjava/lang/String;Ljava/lang/String;Z[Ljava/lang/String;[Ljava/lang/String;ZZ)I
```

Note the extra `I` after `[[I`.  Registering the A11-release form failed with
`NoSuchMethodError`, so the real native stayed installed; it then tripped a
stack canary in `libandroid_runtime+0xfa997` after the spawn command.

## 2. Simplified fork wrapper

`a11artprobe.c` now overrides `Zygote.nativeForkAndSpecialize` with a plain
QNX `fork()` (`zyg_fork_and_specialize`):

- parent returns the child pid;
- child runs `a11_after_fork`, sets `g_patches_applied=0`, and calls
  `Zygote.callPostForkChildHooks(runtimeFlags, false, false, "arm")`.

That call reaches our `ZygoteHooks.nativePostForkChild` hook, which re-applies
the in-memory patches and logs:

```
ZYGFORKAS pid=...
APPCHILD enter pid=... token=... patched=0
APPCHILD: code patches reapplied
```

For app children the real `nativePostForkChild` is deliberately skipped
(`APPCHILD: skipping real postForkChild`): it aborts with
`Check failed: thread_pool_ == nullptr`, because the QNX child inherits a
runtime whose thread pool was never torn down as on Linux.  The inherited
runtime is then driven through the normal Java path.

## 3. App child reached `ActivityThread`

With the socket natives fixed, the app child now runs:

```
ZYGINIT: nativeZygoteInit reached
ActivityThread.<init>
ActivityThread.main
```

Missing natives found and registered in the parent/app child:

- `android.net.NetworkUtils.setAllowNetworkingForProcess(Z)V` — no-op.
- `android.util.Log.isLoggable(String,I)Z` — false.
- `android.app.admin.SecurityLog.isLoggingEnabled()Z` — false.
- `android.os.Binder.getNativeBBinderHolder()J` — fake `0x20000000` in app
  children only (never override system_server's real holder).
- `android.os.Binder.getNativeFinalizer()J` — address of a no-op C function.
- `android.os.Binder.blockUntilThreadAvailable/clearCallingIdentity/
  restoreCallingIdentity` — stubs.
- `com.android.internal.os.BinderInternal.joinThreadPool` /
  `getContextObject` — `getContextObject` returns `FakeServiceManager.get()`
  in app children, so `ServiceManager` uses the local fake registry.
- `android.net.LocalSocketImpl.readba_native`, `read_native`,
  `write_native`, `writeba_native`, `getPeerCredentials_native` — C
  implementations using `descriptor` (not `fd`) and QNX `read`/`write`.
  `sendmsg` is emulated with per-iovec `send()`; `MSG_NOSIGNAL` (0x4000) is
  stripped because QNX returns EINVAL.

## 4. App children are forked but never attach

The app child runs far enough to construct `ApplicationThread`, but its
`attachApplication` goes to the local `DeferredBinder("activity")` /
`FakeServiceManager`; system_server never receives it.  Consequently:

```
ProcessRecord{... a11.home/u0a41} failed to attach
Killing ...: start timeout
```

No cross-process binder transport exists yet.  The fake binder handles
in-process transactions only.

## 5. Memory wall

`zy523` reached phase 1000 (`TotalBootTime 335692 ms`) with 128 KB
CursorWindows (`CWSIZE: 128k`), but system_server then exhausted native
memory:

- `FreeMem` fell to 24 MB / 3072 MB;
- every `ZYGFORKAS` returned `-1`, i.e. `fork()` failed, for 41 attempts;
- 242 `START ... cmp=a11.home/.Home` retries;
- `std::bad_alloc` in system_server and
  `std::__libcpp_tls_set failure in __cxa_get_globals()`.

The app-start retry loop allocates state on every failure and accelerates the
exhaustion.  `fork()` of a ~1 GB system_server also needs substantial free
memory on QNX; once FreeMem is low, the loop cannot recover.

Reducing the CursorWindow size alone was not enough.  Likely next steps:

1. Stop the home-start retry loop after a failed fork (or skip home until the
   binder bridge exists).
2. Reduce the system_server footprint (trim the boot classpath, disable
   background dexopt/PackageManager heavy paths, smaller `-Xmx`).
3. Raise/verify the QNX process memory ceiling and `fork()`/RLIMIT behavior.
4. Implement cross-process binder (or a self-launch workaround) so an app can
   actually attach.

## 6. Device state

- `SystemUI` was moved to
  `root/priv-app-disabled/SystemUI` and `packages.xml`/`package_cache` were
  deleted to stop the ImageWallpaper spawn loop; PMS rebuilt the DB and
  dexopted A11Home.
- To restore SystemUI: move the directory back and delete
  `root/data/system/packages.xml` / `package_cache`, then reboot.
- Latest logs: `out/zy517c.txt` … `out/zy523c.txt`.
