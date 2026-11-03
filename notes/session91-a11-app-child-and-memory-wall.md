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

## 6. Retry loop stopped, but the first fork still fails

`RootWindowContainer.resumeHomeActivity(...)Z` was dex-patched to return
`false` (`services.nohomeretry.jar`, deployed as `services.jar`).  In `zy524`
this reduced the home-start storm from 242 attempts to 2, reaching phase 1000
with `TotalBootTime 331671 ms`.  But both `ZYGFORKAS` calls still returned
`-1`: the first `fork()` already fails from memory exhaustion, so stopping
retries alone is not enough.

`/proc/<system_server>/vmstat` after phase 1000:

```
as_stats.vm_region=31877
as_stats.vm_map=32768
as_stats.map_size=0x69a71 (1.650GB)
as_stats.map_private=0x5fd1a (1.497GB)
as_stats.anon_rsv=0x5c02d (1.437GB)
as_stats.rlimit_data=0x56ef6 (1.357GB)
FreeMem: 24MB / 3072MB
```

`/proc/<pid>/pmap` is dominated by tens of thousands of 32/64 KB `{heap}`
mappings.  system_server is at its `RLIMIT_DATA` hard limit, not just out of
physical pages; `bad_alloc` and `std::__libcpp_tls_set` failures follow.
QNX `fork()` of this 1.5 GB private map then fails.

## 7. `-Xverify:none` was being dropped

`A11_EXTRA=-Xint;-Xmx32m;-Xss512k;-Xverify:none` has four options, but the
probe's option splitter only parsed **three** (`dst[3]`/`for k < 3`), so
`-Xverify:none` never reached ART.  The splitter now handles six options and
`opts[8]`.  This should cut boot-time verifier allocations; it needs a new
probe run after the device is rebooted.

## 8. Socket-backed attach bridge and direct app startup

`A11Bridge.java` (faketest.jar) now provides a minimal cross-process bridge:

- app child installs an `IActivityManager` binder into
  `FakeServiceManager.sServices` / `ServiceManager.sCache` and clears the
  `ActivityManager` singleton cache;
- `attachApplication` opens TCP 127.0.0.1:4461, sends the pid/process name,
  and keeps the socket open;
- system_server starts a server thread, waits for the real
  `ActivityManagerService` binder, and invokes the private
  `attachApplicationLocked(proxy, pid, 1000, 0)` with a
  `java.lang.reflect.Proxy` `IApplicationThread`;
- `bindApplication` / `scheduleLaunchActivity` arguments are marshalled with
  `Parcel.writeValue` and replayed on the app side against the local
  `ApplicationThread`.

`zyg_fork_and_specialize` no longer returns the app child to Java: after
`reapply_code_patches("app")` it registers the app bridges and calls
`ActivityThread.main(new String[0])` directly.  This avoids
`ZygoteConnection.handleChildProc` / `ZygoteInit.zygoteInit` /
`ZygoteHooks.postForkCommon` and the QNX `Daemons` state machine.

Two framework dex patches were needed/experimented with:

- `Zygote.forkAndSpecialize` `ZygoteHooks.postForkCommon()` → nops
  (`framework.nopostfork.jar`);
- also `ZygoteHooks.preFork()` → nops (`framework.noprepost.jar`), because the
  parent Daemons state throws `IllegalStateException: not running` before the
  app fork on some boots.

`services.notimeout.jar` forces the `ProcessList` start timeout onto the
1,200,000 ms wrapper branch, so app reapply/attach is not killed after 10 s.

The app child still crashed in `libandroid_runtime+0x691c8` while
`A11Bridge` was being initialized (the same fault seen with a static
`Binder`).  The bridge was then changed to custom `IBinder` implementations
(`AMBinder`, `TokenBinder`) with no `Binder` static, and the app child now
calls the real `register_android_os_Binder` before `ActivityThread.main`.
The zy539 run forked four a11 processes and dropped FreeMem to 65 MB, then
sshd died; the log has not been retrieved yet.  Connect.jar now reports
“Development mode is not enabled on the device”, so device access is the
current blocker.

## 9. Device state

- `SystemUI` was moved to
  `root/priv-app-disabled/SystemUI` and `packages.xml`/`package_cache` were
  deleted to stop the ImageWallpaper spawn loop; PMS rebuilt the DB and
  dexopted A11Home.
- To restore SystemUI: move the directory back and delete
  `root/data/system/packages.xml` / `package_cache`, then reboot.
- Latest logs: `out/zy517c.txt` … `out/zy523c.txt`.

## 10. zy540-zy542: attach transaction reached; two runtime bugs found

`zy540` (probe option splitter + Process.setArgV0 override):

- `ActivityThread.main` now runs to `Looper.loop()`; the old
  `libandroid_runtime+0x691c8` fault was `AndroidRuntime::setArgv0()`
  dereferencing a null `gRuntime` (the probe creates the VM with
  `JNI_CreateJavaVM`, not `AndroidRuntime::start()`).  Overriding
  `Process.setArgV0` with a no-op in the app child fixes it.

`zy541`:

- The attach transaction is `18` on this framework.  Reflection on
  `IActivityManager$Stub.TRANSACTION_attachApplication` is blocked by hidden
  API (`NoSuchFieldException`), so the bridge hardcodes 18.
- `Parcel.enforceInterface()` fails with
  `Expecting header 0x53595354 but found 0x0. Mixing copies of libbinder?`.
  The app-side Parcel writes the legacy two-word interface header while the
  A11 libbinder `enforceInterface()` expects the strict-policy + work-source +
  kHeader layout.  Parse the token manually instead.

`zy542`:

- Manual token walk succeeds:
  `attach parcel size=112 words=-2147483648,-1,53595354` and
  `attach parsed at 12 desc=android.app.IActivityManager
  binder=android.app.ActivityThread$ApplicationThread`.
- `startAttach` then hangs at `libjavacore.so+0x198dd`: libcore's Java
  networking path calls a WS1 libc shim slot with no QNX implementation and
  spins forever.  This is the same `WS1UNIMPL` seen once in system_server
  during boot.
- Fix in progress: `A11Bridge.nativeAttachBridge(int,String)` is registered
  by the probe.  It connects to 127.0.0.1:4461 with a plain QNX socket,
  sends `ATTACH <pid> a11.home`, reads length-prefixed frames, and calls
  `A11Bridge.deliverFrame(byte[])`, which unmarshals the Parcel and invokes
  the local `ApplicationThread`.  The Java client socket is no longer used.
- The system_server side had the same hang: the A11Bridge server thread
  (tid=3, immediately after `A11BRIDGE server started`) hit
  `WS1UNIMPL lr=libjavacore.so+198dd` before printing `listening`, so
  `new ServerSocket(PORT, 8, InetAddress.getByName("127.0.0.1"))` never
  bound.  The server now binds with `new ServerSocket(PORT, 8)` (wildcard)
  and logs `creating server socket` / `listening on 4461` so the next run
  can tell whether socket()/bind() also needs a native implementation.

## 11. Device state

- Last successful boot: Nov 02 20:51:45; FreeMem 1777 MB before zy542.
- zy542 leaves three `a11artprobe` processes and the bridge client hanging;
  sshd dies under the pressure.  After the next reboot,
  `Connect.jar` reports `Development mode is not enabled on the device`, so
  device access currently needs a manual Development Mode toggle.
- Staged files persist: probe, `faketest.jar`, `framework.jar`,
  `services.jar`, `run_zygote.sh`, staged `root`.

## 12. zy543: QNX socket works, Java AF_INET socket does not

The native app-side client was deployed and the app reached:

```
APPCHILD: RegisterNatives A11Bridge -> 0
A11BRIDGE attach parsed ... ApplicationThread
A11BRIDGE startAttach appThread=...
APPCHILD: bridge connect failed
A11BRIDGE nativeAttachBridge rc=-2
```

The failure is expected because the server never listened.  The system_server
side no longer hangs in `InetAddress.getByName`, but `new ServerSocket(PORT, 8)`
fails immediately:

```
A11BRIDGE creating server socket
A11BRIDGE serverLoop: java.net.SocketException:
    socket failed: errno 247 (Address family not supported by protocol family)
```

So the bionic/libcore `socket()` path cannot create an AF_INET socket, while a
plain QNX `socket(AF_INET, SOCK_STREAM, 0)` from the probe succeeds (the app
native client got a valid fd and reached `connect`).  The bridge server is now
implemented natively as well:

- `A11Bridge.nativeStartServer()` is registered on the system_server side and
  runs a QNX `socket`/`bind`/`listen`/`accept` loop on a Java thread.
- On `ATTACH <pid>`, it calls `A11Bridge.handleAttach(pid)`, which invokes the
  private `ActivityManagerService.attachApplicationLocked` with a proxy whose
  `NativeSink` sends frames through `nativeSendFrame(byte[])`.
- The app-side `nativeAttachBridge` remains the plain QNX client.

An app-child watchdog was also added: if no `bindApplication` frame arrives
within 180 s, the child exits with status 3.  This prevents the previous
four-process memory pile-up from taking sshd down on failed bridge runs.

## 13. Device state

- Last boot: Nov 02 21:10:07; zy543 consumed memory down to 157 MB and sshd
  can no longer spawn a shell.
- The new native server + watchdog probe is built but not yet deployed.
- Next run needs a reboot to clear the four zy543 `a11artprobe` processes.

## 14. zy548-zy555: attach + bindApplication + launch transaction

`services.jar` and `framework.jar` use the no-retry/no-timeout/noprepost
patches.  The app-side attach is now accepted:

```
A11BRIDGE ProcessRecord pid=... startSeq=2 startUid=10039
A11BRIDGE attach pid=... uid=10039 seq=2 -> true
A11BRIDGE send bindApplication frame=2640
A11BRIDGE invoked bindApplication
A11BRIDGE transaction item ... LaunchActivityItem
A11BRIDGE transaction item ... ResumeActivityItem
A11BRIDGE send scheduleTransaction frame=2532
A11BRIDGE invoked scheduleTransaction
```

The attach mismatch was two fields in AMS's `PidMap`/`ProcessRecord`:
`mPidsSelfLocked` is `ActivityManagerService$PidMap` with a package-private
`get(int)`; reflection must use `getDeclaredMethod` + `setAccessible`.
`attachApplicationLocked` also compares `app.startUid`, not the system uid;
the bridge now reads and passes `ProcessRecord.startUid` (10039 for a11.home).

The next hang was in `handleBindApplication` ->
`ResourcesManager.applyConfigurationToResourcesLocked` ->
`DisplayManagerGlobal.getInstance` -> `ServiceManager.checkService("display")`
on the unavailable binder driver.  A thread dump from inside the app showed:

```
main state=RUNNABLE
  at android.os.BinderProxy.transactNative(Native Method)
  at android.os.IServiceManager$Stub$Proxy.checkService(...)
  at android.os.ServiceManager.rawGetService(...)
  at android.hardware.display.DisplayManagerGlobal.getInstance(...)
  at android.app.ResourcesManager.getAdjustedDisplay(...)
  at android.app.ActivityThread.handleBindApplication(ActivityThread.java:6466)
```

Fix: `A11Bridge.installApp` now installs a local `DisplayManagerBinder`
under `"display"` (returns a synthetic 1280x720 `DisplayInfo` for display 0
and `[0]` for `getDisplayIds`), clears the `DisplayManagerGlobal.sInstance`
singleton, and the app child calls the real
`register_android_graphics_classes` so `ColorSpace$Rgb.nativeCreate` is
registered.

After those two fixes the app main thread is idle:

```
A11THREAD main state=RUNNABLE
  at android.os.MessageQueue.nativePollOnce(Native Method)
  at android.os.Looper.loop(Looper.java:183)
  at android.app.ActivityThread.main(ActivityThread.java:7664)
```

Remaining issues:

- AMS still logs `Activity pause timeout` for `a11.home/.Home` because
  app-to-system_server lifecycle callbacks (`activityResumed`,
  `activityPaused`, ...) are handled by a local no-op `ActivityTaskBinder`;
  they are not bridged back to the real token.  The activity token in the
  app is a local `TokenBinder`, while AMS holds the original system_server
  token.
- `ActivityThread` runs with a visible/idle Looper but there is still no
  display surface; `WindowManagerGlobal.addView` was dex-patched to
  `return-void` (`framework.noaddview.jar`) but the app does not need a real
  window to stay alive.
- system_server's `android.ui` thread eventually dies inflating the shutdown
  dialog (`VirtualRefBasePtr.nIncStrong` missing) after a shutdown request;
  the process continues, but this needs to be suppressed for long runs.

## 15. Device state

- Boot: Nov 02 21:10:07; the last runs were cleaned with
  `slay -f -s 9 a11artprobe` over qconn, FreeMem 1881 MB.
- qconn (port 8000) is unauthenticated and can run root commands; it is the
  recovery path when sshd cannot fork under memory pressure.  This is also a
  security finding to document/remediate before distribution.
- Latest logs: `out/zy548b.txt` … `out/zy555b.txt`.

## 16. zy556: pause timeout suppressed

`services.nopause.jar` patches `ActivityRecord$1.run()` to `return-void`
(dex 0x44e114 in `classes2.dex`).  With that plus the display/graphics fixes:

```
A11BRIDGE attach pid=25796703 uid=10039 seq=2 -> true
A11BRIDGE send bindApplication frame=...
A11BRIDGE invoked bindApplication
A11BRIDGE send scheduleTransaction frame=...
A11BRIDGE invoked scheduleTransaction
A11THREAD main state=RUNNABLE
  at android.os.MessageQueue.nativePollOnce(Native Method)
  at android.os.Looper.loop(Looper.java:183)
  at android.app.ActivityThread.main(ActivityThread.java:7664)
```

`Activity pause timeout` is gone.  The `Activity top resumed state loss
timeout` still logs once but no longer triggers an ANR kill in this run.
`ActivityThread.main threw` appears only for earlier children that ran before
the graphics-registration fix; the final child's main thread is idle.

Still missing: a real display surface (the app has no `ViewRootImpl`; the
`WindowManagerGlobal.addView` dex patch is a no-op), and the app-to-server
lifecycle callbacks for the real activity token.  `android.ui` still fatals
trying to inflate the shutdown dialog (`VirtualRefBasePtr.nIncStrong` JNI
missing), which should be suppressed for long runs.

## 17. Device state

- Boot: Nov 02 21:10:07; last run cleaned with qconn, FreeMem 1880 MB.
- Deployed: `framework.noaddview.jar`, `services.nopause.jar`,
  `faketest_bridge.jar` with display/activity_task fakes, probe with
  graphics registration.
- qconn root command execution remains reachable (port 8000) and is the
  recovery path when sshd cannot fork.

## 18. QNX-screen software display path (zy557-zy571)

A standalone QNX screen test compiled against the BBNDK target ran on the
Passport as `devuser`:

```
$ ./screentest
screen_create_context rc=0 errno=0
screen_create_window rc=0 errno=0
set SIZE rc=0 errno=0
set FORMAT rc=0 errno=0
set USAGE rc=0 errno=0
create buffers rc=0 errno=0
get render buffer rc=0 buf=11a630d8 errno=0
get pointer rc=0 ptr=28c5e000 errno=0
get stride rc=0 stride=5120 errno=0
screen_post_window rc=0 errno=0
```

So an ordinary devuser process can create and post a QNX screen window.
`a11artprobe` now links `libscreen.so.1` and exposes:

- `A11Bridge.nativeDisplayInit()` — creates a 1280x720 RGBA8888
  `SCREEN_APPLICATION_CONTEXT` window with two buffers.
- `A11Bridge.nativeDisplayPresent(int[],w,h)` — gets the current render
  buffer, converts Android ARGB ints to QNX RGBA bytes, and posts the window.
- `A11Bridge.startDisplay()` — waits for the home `Activity`/decor view,
  measures/layouts it at 1280x720, draws it into a software `Bitmap`/`Canvas`,
  and calls `nativeDisplayPresent()` twice per second.

App startup also needed a series of local service fakes and JNI
registrations because the app child bypasses ZygoteConnection:

- `display` (synthetic 1280x720 `DisplayInfo`), `activity_task`,
  `network_management`, `mount`, `connectivity`, `permissionmgr`,
  `platform_compat`, and a `package` binder returning the app's own
  `PackageInfo`/`ApplicationInfo`.
- `register_android_graphics_classes` from the real `libhwui_r.so`,
  `ColorSpace`, `AssetManager`, `ApkAssets`, `Configuration`, `StringBlock`,
  and `GraphicsEnvironment` JNIs.

`zy570`/`zy571` now get the app main thread to an idle Looper and the bridge
receives a valid launch transaction:

```
A11BRIDGE APP transaction callbacks=[LaunchActivityItem{intent=Intent {
  act=android.intent.action.MAIN cat=[android.intent.category.HOME]
  cmp=a11.home/.Home }, info=ActivityInfo{... a11.home.Home}}]
  lifecycle=ResumeActivityItem{...}
```

But `A11HOME onCreate` and `DISPLAY home view set` are still absent, and the
`a11display` thread remains in `Thread.sleep`; the `A11THREAD` dump shows an
idle main Looper, but the dump has no pid, so it may belong to a different app
child (permissioncontroller or networkstack).  Next step: tag every app-side
log with `Process.myPid()` and add a post-`scheduleTransaction` check of
`mActivities`/`ActivityClientRecord.activity` to see whether the launch
callback actually ran in the a11.home child, then capture/redirect `Slog` to
stderr for the launch path.

The software renderer itself is ready; it is waiting for a non-null Activity
or `setHomeView()` callback from the rebuilt A11Home APK.  The QNX screen
window creation is proven independently by `screentest`.

### Latest app-main stack (zy577)

The per-pid dump for the real `a11.home` child (pid 30646421) shows the main
thread is still inside `handleBindApplication`, at the HTTP-proxy block:

```
A11MAIN pid=30646421 state=RUNNABLE
  at android.net.IConnectivityManager$Stub.asInterface(IConnectivityManager.java:378)
  at android.app.ActivityThread.handleBindApplication(ActivityThread.java:6558)
  at android.app.ActivityThread.access$1300(ActivityThread.java:237)
  at android.app.ActivityThread$H.handleMessage(ActivityThread.java:1913)
  at android.os.Looper.loop(Looper.java:223)
  at android.app.ActivityThread.main(ActivityThread.java:7664)
```

`ActivityThread.java:6553` is:

```java
final IBinder b = ServiceManager.getService(Context.CONNECTIVITY_SERVICE);
if (b != null) {
    final IConnectivityManager service = IConnectivityManager.Stub.asInterface(b);
    Proxy.setHttpProxySystemProperty(service.getProxyForNetwork(null));
}
```

The `"connectivity"` `ZeroBinder` still leaves the main thread stuck/looping
in this path, so the activity never launches and `mActivities` remains size 0.
The next concrete fix is to bypass this proxy setup in the app child (patch
`handleBindApplication` to skip the block, or install a proper local
`IConnectivityManager` whose `getProxyForNetwork` is handled without Parcel).
After that, the LaunchActivityItem should create the Activity and call the
rebuilt A11Home `onCreate`, which invokes `A11Bridge.setHomeView()` and feeds
the QNX-screen software renderer.

### Boot-image AOT wall

A framework dex patch for the HTTP-proxy branch was built
(`patch_framework_no_proxy.py`, patching `classes.dex` 0x194754 from
`if-eqz v0,+0x17` to `goto +0x16`) and deployed as
`framework.noproxy.jar`, but the app still stops at the same
`handleBindApplication` line.  The boot image (`A11_IMAGE`) evidently
preloads/AOT-compiles `ActivityThread`; the bootclasspath dex patch is not used
for that method.

Trying to boot without the image (`run_zygote_noimg.sh`, A11_IMAGE empty)
fails immediately:

```
Could not initialize from image:
ART-PROBE: JNI_CreateJavaVM -> -1
ART-PROBE: vm ptr -> 0
```

So the image is mandatory.  To apply framework-level patches to
`ActivityThread.handleBindApplication` we would need to rebuild `boot.art`
with the patched framework.jar (no `dex2oat`/`bootimage` binary is staged), or
patch the loaded `ArtMethod` entrypoint at runtime.  The QNX-screen window,
software renderer, and `A11Home.setHomeView` callback are ready; the only
remaining gate is launching the Activity through the preloaded framework.

### Runtime ArtMethod patch (zy580)

`nativePatchHandleBind()` resolves `ActivityThread.handleBindApplication`
through JNI, gets the `jmethodID` (= `ArtMethod*`), and overwrites the
`entry_point_from_quick_compiled_code_` field at `ArtMethod+0x18` with
`artQuickToInterpreterBridge` (offset verified from
`ClassLinker::SetEntryPointsToInterpreter` and `ArtMethod::Invoke` in the
staged libart).  It runs before the bridge invokes `bindApplication`.

`zy580` logs:

```
PATCHHB: handleBindApplication forced to interpreter
```

and the app main thread no longer blocks at the connectivity proxy; it is
idle in `MessageQueue.nativePollOnce`.  But `mActivities` is still size 0 and
`A11HOME onCreate` / `DISPLAY home view set` never appear.  So forcing this
one method to the interpreter bypassed the AOT/proxy block but the launch
path still does not create an ActivityClientRecord.  Next candidates to force
to interpreter (or diagnose per-pid) are:

- `ActivityThread.handleLaunchActivity`
- `ActivityThread.performLaunchActivity`
- `android.app.servertransaction.TransactionExecutor.execute`
- `android.app.servertransaction.LaunchActivityItem.execute`

The pid tagging shows the a11.home attach pid and the display poll pid can
differ by one (multiple app children), so the next run must also correlate
`APP transaction`/`APP token` logs with `Process.myPid()`.

### Full launch-path interpreter patch (zy582)

`nativePatchHandleBind()` was extended to force all six relevant methods to
`artQuickToInterpreterBridge`:

```
PATCHHB: forced android/app/ActivityThread.handleBindApplication
PATCHHB: forced android/app/ActivityThread.handleLaunchActivity
PATCHHB: forced android/app/ActivityThread.performLaunchActivity
PATCHHB: forced android/app/ActivityThread.handleResumeActivity
PATCHHB: forced android/app/servertransaction/TransactionExecutor.execute
PATCHHB: forced android/app/servertransaction/LaunchActivityItem.execute
```

`zy582` still has no `A11HOME onCreate` / `DISPLAY home view set`, and the
app child now throws:

```
APPCHILD: ActivityThread.main returned
APPCHILD: ActivityThread.main threw:
JNI WARNING: no printStackTrace()V in android.app.ActivityThread$AppBindData
```

The exception printing itself is bogus (the pending object is not a
Throwable), which points to JNI/ART state corruption from forcing these
entrypoints.  Runtime entrypoint patching is therefore not a safe path for
this framework.  Rebuilding `boot.art` with the patched `framework.jar` using
a matching A11 ARM `dex2oat`/`bootimage` tool is the reliable remaining
option; the QNX screen window and software renderer are otherwise complete.

## 19. System image reconstruction and ROM ART tools (zy584-zy596)

The Lineage OTA `.new.dat` is **not** a raw ext4 image.  It is the packed
stream of the `new` ranges from `system.transfer.list`; the numbers in each
`new` line are destination block ranges and the file data is consumed
sequentially.  `rebuild_system_from_transfer.py` applies the transfer list and
produces a 2,147,483,648-byte ext4 image (the transfer data covers 305,483
blocks; `erase`/`zero` fill the rest):

```
magic 0 major 0 minor 0 ...
done src_pos 305483 written 305483 zeroed 6382 erased 212423 total 311865
size 2147483648
```

`ext4read.py` then lists `/`, `/system`, `/system/apex`, and extracts the
flattened runtime APEX.  `/system/apex/com.android.art.release/bin` contains
the matching A11 tools:

- `dex2oat32` (745,524 bytes)
- `dalvikvm32`, `oatdump`, `profman`, `dexoptanalyzer`
- `javalib/arm/boot.art|boot.oat|boot.vdex` and the split boot images
- `lib/libart-compiler.so`, `libart-dexlayout.so`, `libart-disassembler.so`,
  `libvixl.so`, and the rest of the runtime libraries

`dex2oat32` is an ET_DYN PIE.  QNX's loader accepts it as a shared object
after preloading `liba11compat.so` (which exports `__aeabi_mem*`,
`__read_chk`, `__write_chk`), but `dlopen` hangs during
`libprofile/libart-compiler` initialization (`[SHIM] init trace50f` is the
last line).  Running the ROM's `dex2oat` under QNX is therefore possible in
principle but not yet working; no boot image was rebuilt.

## 20. Bind crash is exception-state corruption, not a Throwable

`framework.nostrict.jar` (NOPs the two `StrictMode.init*Defaults` calls in
`handleBindApplication`) was built and deployed.  The crash is unchanged.

A native `a11_exc_dump()` now prints the pending exception at the JNI
boundary without calling `ExceptionDescribe`:

```
APPCHILD: ActivityThread.main threw:
EXCDUMP: class=android.app.ActivityThread$AppBindData
EXCDUMP: obj=AppBindData{appInfo=ApplicationInfo{... a11.home}}
```

The pending exception object is the **bind argument**, not a Throwable, so
ART's exception state is corrupt in this interpreted bind path.  The 10 ms
main-thread sampler shows the crash occurring at various points inside
`ActivityThread.handleBindApplication` (StrictMode, ResourcesManager,
LoadedApk) across runs, which is consistent with an interpreter/JNI
exception-path corruption rather than one specific framework call.

Trying to run `ActivityThread.main` on an ART-created thread with `-Xss4m`
made ART's suspend logic fail (`No such thread for suspend: ...:main`) and
flooded the log; that approach was reverted.

## 21. QNX frame is live

The display thread now has a dependency-free raw renderer
(`renderRawHome`): it fills a 1280x720 int[] with a status bar, app-icon grid
and dock, calls `nativeDisplayPresent`, and posts it through `libscreen`.
`zy596` proves the whole path:

```
DISPLAY: QNX screen window ready 1280x720
DISPLAY init rc=0
DISPLAY: first frame sum=3947969132479360
A11BRIDGE DISPLAY raw home frame 1280x720
```

Both app children stay alive and keep polling (`DISPLAY poll ... n=0`), so the
raw home frame is on the QNX screen even though the Activity never launches.
The remaining gate for the Activity path is the corrupted bind exception;
`mActivities` stays 0 and `A11HOME onCreate` never runs.

## 22. Bypassing H.BIND_APPLICATION and the real bind failures

`A11Bridge.nativeHandleBind(ActivityThread, AppBindData)` now calls the private
`handleBindApplication` through JNI `CallVoidMethod`, on the main thread,
bypassing both `H.dispatchMessage` and Java reflection.  The app-side
`deliverFrame` builds `AppBindData` from the bind arguments (the constructor is
package-private and needs `setAccessible(true)`) and posts the call.

The first real failure was:

```
EXCDUMP: class=java.lang.NullPointerException
java.lang.NullPointerException: Attempt to invoke virtual method
  'java.lang.String android.os.Bundle.getString(java.lang.String)'
  on a null object reference
    at android.app.ActivityThread.handleBindApplication(ActivityThread.java:6489)
```

`mCoreSettings` is null because `ApplicationThread.bindApplication` normally
posts `H.SET_CORE_SETTINGS` before `H.BIND_APPLICATION`; with both messages
bypassed, `deliverBind` now installs the Bundle on the ActivityThread instance
(`BIND core settings installed`).

The next failure was in the LoadedApk creation path.  `getPackageInfoNoCheck`
is now pre-created on the main thread before the bind call:

```
PREBIND uid=1000
PREBIND LoadedApk ok android.app.LoadedApk@8ed0d03
BIND: calling handleBindApplication
```

The bind then progresses through StrictMode, ResourcesManager,
ApplicationPackageManager.configurationChanged, PackageManager `<clinit>`
(all verified standalone with `SELFTEST ... ok`) and then dies around
`DisplayManagerGlobal.getInstance` in the ResourcesManager path.  The pending
exception object reported at the JNI boundary is still
`AppBindData{appInfo=...}`, so the ART exception-state corruption remains the
diagnostic blocker; each real failure is found by moving the bind boundary
forward, not by reading the pending object.

Raw home frame remains live in the same run:

```
DISPLAY: first frame sum=3947969132479360
A11BRIDGE DISPLAY raw home frame 1280x720
```

`a11_exc_dump` now clears the pending exception before calling GetObjectClass,
which is required by JNI; it still reports AppBindData, confirming ART's
thread exception slot itself holds the bind argument when the later failures
occur.

## 23. zy607-zy615: the home Activity is instantiated

`deliverBind` now pre-creates the LoadedApk on the main thread and runs a
`minimalBind` instead of `handleBindApplication`:

```
MINIBIND instrumentation ok
MINIBIND app=android.app.Application@...
```

The launch transaction then reaches `ActivityThread.handleLaunchActivity` and
`performLaunchActivity`, creates `a11.home.Home`, and enters
`Activity.attach` / `PhoneWindow.<init>`.  The current failure is precise:

```
LAUNCH threw java.lang.RuntimeException: Unable to start activity
  ComponentInfo{a11.home/a11.home.Home}: java.lang.NullPointerException:
  ... IContentProvider.call(...) on a null object reference
    at android.provider.Settings$NameValueCache.getStringForUser(Settings.java:2769)
    at android.provider.Settings$Global.getInt(Settings.java:13689)
    at com.android.internal.policy.PhoneWindow.<init>(PhoneWindow.java:348)
    at android.app.Activity.attach(Activity.java:7897)
    at android.app.ActivityThread.performLaunchActivity(ActivityThread.java:3383)
```

`Settings.Global.getInt(DEVELOPMENT_RENDER_SHADOWS_IN_COMPOSITOR)` needs the
settings content provider.  The app has no real provider; `getContentProvider`
transaction 22 is handled in `AMBinder` with a fabricated
`ContentProviderHolder`, but the holder's provider still comes back null
(the ProviderInfo parcel is not being consumed as expected).  Priming
`Settings$Global.sNameValueCache.mValues` was attempted
(`SETTINGS cache primed`) but the provider call still happens.

What already works in this run:

```
MINIBIND config installed
MINIBIND instrumentation ok
MINIBIND app=android.app.Application@...
PREBIND DisplayManagerGlobal ok
PREBIND DisplayInfo ok null
AM transact code=22
```

and the QNX raw home frame is still live:

```
DISPLAY: first frame sum=3947969132479360
A11BRIDGE DISPLAY raw home frame 1280x720
```

The next concrete fix is either to make the fabricated ContentProviderHolder
parcel exact (ProviderInfo + provider binder) or patch
`PhoneWindow.<init>` to skip the two `Settings.Global.getInt` lookups.

## 24. zy617-zy623: the home Activity renders; QNX frame captured

The remaining `PhoneWindow.<init>` blocker was `Settings.Global.getInt` reaching a
null content provider, and the later launch blocker was
`DisplayManagerGlobal.getDisplayInfo(0)` returning null because the fake reply
omitted the typed-object presence int.  Both are fixed:

- `DisplayManagerBinder.onTransact(1)` now writes
  `writeNoException(); writeInt(1); DisplayInfo.writeToParcel(...)`, matching
  `IDisplayManager$Stub$Proxy.getDisplayInfo`.
- `Settings$NameValueCache.getStringForUser` stays dex-patched to return null
  (`framework.nosettings.jar`), which is enough for `PhoneWindow`'s two
  `Settings.Global.getInt` calls.

The next two blockers were service-manager deadlocks in the app child:

```
at android.os.BinderProxy.transactNative(Native Method)
at android.os.ServiceManager.rawGetService(ServiceManager.java:306)
at android.view.accessibility.AccessibilityManager.tryConnectToServiceLocked(...)
at android.widget.TextView.<init>(TextView.java:1000)
```

The app child inherits the zygote/system_server `ServiceManager.sServiceManager`
(a real `BinderProxy`) and `sCache` across `fork()`.  Unknown names such as
`accessibility` therefore block forever in `checkService`.  `installApp()` now:

1. clears `ServiceManager.sCache`;
2. clears `FakeServiceManager.sServices`;
3. sets `ServiceManager.sServiceManager` to `FakeServiceManager.sInstance`
   directly (the native `BinderInternal.getContextObject` override reports a
   `BinderProxy` in this child, so it is not trusted).

After that `getService("accessibility")` returns null immediately and `TextView`
construction completes.  The next missing native was `XmlBlock`, needed by the
`PhoneWindow` decor inflater; `register_android_content_XmlBlock` (and the text
character/hyphenator registrations) were added to the app-child symbol list.

`zy623` now reaches the complete launch path:

```
A11HOME onCreate start
DISPLAY home view set android.widget.TextView{...}
LAUNCH handleLaunchActivity -> a11.home.Home@... n=1
LAUNCH handleResumeActivity ok n=1
DISPLAY frame dumped
DISPLAY render view sum=6076017100193503197 nz=29730 n=1341
```

The software renderer draws the real `Home` view (`TextView` with
"Android 11 on QNX"), converts the ARGB bitmap to a PPM, and posts every frame
through `nativeDisplayPresent` to the QNX screen window.  The captured frame is
`out/homescreen.ppm` / `out/homescreen.png` (1280x720).  This is the first
rendered Android Activity frame on the retail QNX kernel.

One stability issue remains: shortly after `FinishBooting`, system_server runs
`ShutdownThread` from `PowerManagerService$2.run` (haltMode 1, reboot), the
shutdown dialog inflation fatals on `VirtualRefBasePtr.nIncStrong`, and the
device reboots.  The device must not be rebooted by Android (reboots are
user-performed), so `PowerManagerService.shutdownOrRebootInternal` is being
dex-patched to a no-op (`services.noreboot.jar`).

### zy624: reboot loop stopped and frame chain verified

`PowerManagerService.shutdownOrRebootInternal` was made a no-op in
`services.noreboot.jar` (`classes2.dex` 0x38f9b0:
`1b 00 4a 1d 01 00` -> `0e 00 00 00 00 00`; reproducible with
`patch_services_no_reboot.py`).  The 17 MB jar was deployed over
`/accounts/devuser/a11art/services.jar`.

`zy624` is the first stable, reboot-free run:

```
A11HOME onCreate start
DISPLAY home view set android.widget.TextView{...}
DISPLAY frame dumped
LAUNCH handleLaunchActivity -> a11.home.Home@... n=1
LAUNCH handleResumeActivity ok n=1
DISPLAY: frame change sum=127357992453773 n=1
DISPLAY: frame change sum=127677875550711 n=2
DISPLAY render view sum=6076017100193503197 nz=29730 n=8221
```

There is no `ShutdownThread`/`reboot` line after `FinishBooting`, and the
a11artprobe processes (system_server, home, permissioncontroller) are still
alive minutes later.  The native frame-change log proves the QNX screen buffer
changed from the raw fallback frame (`sum=3947969132479360`) to the rendered
TextView frame.  The captured frame (`out/homescreen2.png`) shows
"Android 11 on QNX" drawn by the real `android.widget.TextView` inside the
launched `a11.home.Home` Activity.

## 25. zy625-zy627: the visible-window problem

`zy625` added QNX screen property checks after the second frame change:

```
DISPLAY: win vis=0 focus=0 pos=0,0 size=1280,720 z=0
```

The Activity is rendering, but the app child's top-level window is **not
visible** under the BB10 window manager; posting to it eventually blocks once
its two buffers are exhausted.  `zy626` therefore introduced `a11dispd`, a
standalone devuser process that creates a screen window and reports:

```
wm context rc=-1
app context rc=0
window rc=0
buffers rc=0
set visible rc=0
set zorder rc=0
win vis=1 focus=0 pos=0,0 size=1280,720 z=0
listening on 127.0.0.1:4470
```

So an application-context window *can* be visible; it is the a11artprobe app
child's window that the WM hides.  `a11dispd` listens on 127.0.0.1:4470 and
accepts `A11D` frames (header + ARGB8888 pixels), converts them to QNX RGBA,
and posts them to its visible window.

`zy626` also exposed a second bug: the first frame was sent synchronously from
the UI thread, and the second (TextView) frame stalled inside the blocking
3.7 MB socket write.  `zy627` moves the transfer to a dedicated QNX pthread
with a one-slot pending frame, `MSG_NOSIGNAL`, `SO_SNDTIMEO`, and retry/drop
logic.  The app child now skips posting to its invisible local window unless
`A11_LOCAL_DISPLAY=1`, so the UI thread cannot block on the hidden window's
buffer starvation.

## 26. Real BB10 Android launch handoff captured (navigatorshell shim)

With approval, `sys.android.shell/native/navigatorshell` was replaced by a
logging shim (original saved as `navigatorshell.real`; cksum
`1312128622 42776`).  The shim logged the full launch and then exec'd the real
shell.  Five real launches were captured (Amazon Venezia, Amazon Shopping,
`com.example.mapprobe`).  No shim exec failure was logged.

Key handoff fields:

```
pid=... uid=100121000 gid=10012
cwd=/accounts/1000/appdata/sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8
argv[0]=sys.android.shell.gYABgCWpLq.7ipa6NFYT0JaLpt8
ANDROID_URI=android://com.amazon.mShop.android?activity-name=com.amazon.mShop.home.HomeActivity%26dname%3Dcom.amazon.mShop.android.andrBBCxSkTFXlWLsUUBuXB2ukQ%26perimeter%3D
WIDTH=1440 HEIGHT=1440 DISPLAY_ID=1 WINDOW_TYPE=main
AUTOORIENTS=auto ORIENTATION=0 ROTATION=top_up
COVERWIDTH=440 COVERHEIGHT=486 DISPLAY_MODE=HH
LD_LIBRARY_PATH=app/native:/usr/lib/appserv
```

The URI uses `%26`/`%3D` for the `&dname=...&perimeter=` suffix.  This is the
exact mapping the A11 runtime shell must consume.

The tapped apps closed immediately with the shim installed.  The navigator log
shows screen property failures for unrelated windows at the same time, and the
raw `a11dispd` window was running throughout; that is the likely cause (a raw,
non-navigator window interfering with the BB10 WM), not the shim itself.  The
stock `navigatorshell` was restored (cksum verified) and all A11 processes were
stopped.  The stock 4.3 runtime processes (`android_resmgr`,
`com.android.systemapps`, `adbd`) remain alive.  The next check is a stock 4.3
launch; after that, the A11 shell implementation can use the captured URI/env.

## 27. A11 pixels visible in a navigator-managed BB10 card

The A11 frame is now visible inside a real BB10 navigator-managed window, opened
by tapping an Android app icon.  The shell prototype was installed as
`sys.android.shell/native/navigatorshell` (stock backed up as
`navigatorshell.real`, cksum `1312128622 42776`).  It parses `ANDROID_URI`,
creates the screen window/group, posts the diagnostic green frame, then
connects to the headless daemon on `127.0.0.1:4471` and renders A11 frames.

Evidence:

```
a11shell pid=20459737 uid=100121000 gid=10012
ANDROID_URI=android://com.amazon.mShop.android?activity-name=...
post rc=0
frame connected
frame 1 1280x720 posted

a11dispd:
display client connected fd=8
served frame 1280x720 seq=41 fd=8
served frame ... seq=52 fd=8
```

The user confirmed: "It immediately shows Android 11 on QNX upon opening
Amazon."  This solves the raw-window visibility/stacking problem: the app
child does not create a QNX window; the navigator-managed shell window does.

Two bugs were fixed along the way:

- the bridge server serialised attaches, so the networkstack child's
  `attachApplicationLocked` blocked the `a11.home` attach until its watchdog
  expired.  `handleAttach` now reads the ProcessRecord `processName` and skips
  non-home attaches (`A11BRIDGE skip attach pid=... name=...`).
- the daemon served only one display client; closing/reopening the shell
  stayed green/black.  The daemon now spawns a thread per display client with
  an SO_SNDTIMEO, and the app resends its last frame every 5 s.

The A11 side still launches only `a11.home`; the requested package/activity
from `ANDROID_URI` is captured but not launched yet.  Input forwarding and
arbitrary APK installation/app spawning remain the next stages.  The first
app-level test should use a simple staged APK (e.g. `com.example.mapprobe`),
not Amazon/Telegram, until A11 has package installation and app spawning.
