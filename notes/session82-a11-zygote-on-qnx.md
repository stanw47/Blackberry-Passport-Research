# Session 82 — A11 Zygote runs on QNX

Date 2026-10-31. Device: Passport E538, QNX 8.0. Staging:
`/accounts/devuser/a11art`. Follows session 81 (JNI_CreateJavaVM success).

## Headline

The real Android 11 `com.android.internal.os.ZygoteInit` now runs to its
command loop on QNX:

```
cd /accounts/devuser/a11art && sh run_zygote.sh zygote
ZYG: calling ZygoteInit.main
Zygote: Accepting command socket connections
```

At 35 s and 70 s the process was still alive with its main thread blocked
in the zygote select loop:

```
pid tid name               prio STATE       Blocked
77275227   1 ./a11artprobe  10r SIGWAITINFO
77275227   2 ./a11artprobe  10r CONDVAR  (0x781f697c)
...

srw-r--r-- 1 devuser devuser 0 Nov  ... usap_pool.sock
srw-r--r-- 1 devuser devuser 0 Nov  ... zygote.sock
```

This is Zygote in `--enable-lazy-preload` mode (preload is deferred to the
first fork), which is a supported A11 configuration. `ZygoteServer` has
constructed both the primary zygote socket and the USAP pool socket, and
`runSelectLoop()` is waiting for a command.

## What it took (building on session 81)

### 1. Full A11 boot class path

The image's six components must stay first, in the image's order
(`core-oj, core-libart, core-icu4j, okhttp, bouncycastle, apache-xml`);
everything else is appended. Adding `conscrypt` inside the first six made
ART look for a nonexistent `boot-conscrypt.art`.

The extra jars (all extracted from `F:\a11\system.img`):
`conscrypt.jar` (conscrypt APEX), `framework.jar`, `ext.jar`,
`telephony-common.jar`, `ims-common.jar`, `voip-common.jar`,
`android.hidl.base-V1.0-java.jar`, `android.hidl.manager-V1.0-java.jar`,
`android.test.base.jar`, `android.test.mock.jar`, `android.test.runner.jar`,
`org.apache.http.legacy.jar`, `framework-atb-backward-compatibility.jar`.

`framework.jar` has four stored dex files and is used uncompressed.

### 2. Native shims registered from the probe

`libandroid_runtime` is far too large a dependency closure (66 NEEDED
libraries, graphics/audio/camera/sqlite) to load during bring-up, so the
probe registers minimal implementations of the natives ZygoteInit touches:

| Class | Natives |
|---|---|
| `android.util.Log` | `logger_entry_max_payload_native`, `println_native` (writes to stderr) |
| `android.os.SystemClock` | `elapsedRealtime`, `elapsedRealtimeNanos`, `uptimeMillis` |
| `android.os.SystemProperties` | `native_get`, `native_get_int/long/boolean`, `native_set`, change callbacks |
| `android.os.Trace` | tag queries + all trace begin/end/counter (no-ops) |
| `android.util.EventLog` | all `writeEvent` overloads, `readEvents*` (no-ops) |
| `com.android.internal.os.Zygote` | `nativeInitNativeState`, `nativeAllowFileAcrossFork`, `nativePreApplicationInit`, `nativeInstallSeccompUidGidFilter`, `nativeSupportsTaggedPointers`, `nativeParseSigChld`, and the USAP-pool natives |

`SystemProperties` returns A11 defaults and reports
`sys.boot_completed=1`, which skips the boot-time `FrameworkStatsLog`
block that otherwise throws `NoClassDefFoundError` (that block needs
`android.os.StatsDimensionsValue`, which this image does not contain).

### 3. libopenjdk preload (ZipFile mmap)

`java.util.zip.ZipFile` lives in `libopenjdk.so`. It was loaded after the
GOT interposer, so its `mmap64` bound straight to QNX, where
`ZipFile`'s CEN mmap failed. Adding `libopenjdk.so` to the preload list
(before `interpose_pthreads`) makes the shim apply, and jar loading works.

### 4. QNX `struct dirent` translation

QNX's 32-bit `struct dirent` is:
`d_ino(8), d_offset(8), d_reclen(2), d_namelen(2), d_name at 20`;
bionic's is `d_ino(8), d_off(8), d_reclen(2), d_type(1), d_name at 19`.
Java's `File.list()` therefore read names shifted by one byte, with an
empty first entry, and ICU's recursive directory walk looped until
`StackOverflowError: stack size 504KB`.

`a11compat.c` now exports `a11_readdir64`/`a11_readdir` that call QNX
`readdir64` and convert into the bionic layout (`d_type = DT_UNKNOWN`, so
Java stats each entry). GOT-interposed like the other libc shims.

### 5. Socket options

`libopenjdk` called `getsockopt`; the ws1 shim had no binding and landed on
its permanent `WS1MISS` spin stub. `a11_getsockopt`/`a11_setsockopt`
resolve the real functions from `/proc/boot/libsocket.so.3` and are
GOT-interposed.

### 6. Zygote sockets

Real zygote gets its sockets from init via `ANDROID_SOCKET_zygote` and
`ANDROID_SOCKET_usap_pool_primary`. The probe creates two AF_UNIX stream
sockets before `JNI_CreateJavaVM` (QNX `sun_len` layout), binds them to
`/accounts/devuser/a11art/{zygote,usap_pool}.sock`, listens, and exports
the fd numbers in those variables. Java's `LocalServerSocket(fd)` then
wraps them and `runSelectLoop()` blocks in the QNX select.

`setup_zygote_socket()` resolves `socket/bind/listen/unlink` from
`/proc/boot/libsocket.so.3`; using `dlopen("libc.so.3")` returns the ws1
shim (same SONAME) and spins.

### 7. `gcAndFinalize` patch

`ZygoteInit.gcAndFinalize()` calls `VMRuntime.runFinalizationSync()`,
which on QNX spins forever in a finalizer (confirmed with the isolated
`zygsteps` mode: `System.gc()` returns, `System.runFinalization()` never
does). For bring-up, `tools/a11-player/art/patch_zygote_dex_inplace.py`
patches the dex **in place**:

- `gcAndFinalize` code item: `return-void` followed by `nop` padding
  (keeps `insns_size`/`tries_size` unchanged so the verifier stays happy);
- dex Adler-32 checksum refreshed; the dex signature field is left
  untouched; the zip entry and central-directory CRC fields are updated;
- compression/offsets/order of all jar entries are preserved (a full
  repack with deflated dex files makes ART report `ClassNotFoundException`
  for every framework class).

Only `classes3.dex` is patched; the original jar is still available at
`tools/a11-player/art/out/jars/framework.jar`.

### 8. Heap caps

Without caps ART reserves two 512 MB heap regions plus the image/oat
reservations and can fail `JNI_CreateJavaVM` at the 4 MB card table with
`Not enough memory`. `run_zygote.sh` now uses:

```
A11_EXTRA='-Xint;-Xmx64m;-Xms8m'
```

which is stable across repeated runs.

## Reproduce

```
cd /accounts/devuser/a11art
sh run_zygote.sh zygote
```

Expect `Zygote: Accepting command socket connections` and a process whose
main thread is in `SIGWAITINFO` (select loop) with `zygote.sock` present.

Diagnostics also available:
- `sh run_zygote.sh zygsteps` — isolated start/stop/initNativeState/
  ZygoteServer checks without entering the select loop;
- `a11artprobe create` — plain JNI_CreateJavaVM smoke test.

## Remaining blockers

1. **Non-lazy preload** (`preloadClasses`/`preloadResources`) has not been
   completed. It reads `/system/etc/preloaded-classes` (permission denied
   on the stock `/system`) and needs the A11 file staged/redirected plus
   `libandroid_runtime`-style asset natives (Resources/AssetManager), or
   can stay lazy until the first fork.
2. **system_server fork**: `--start-system-server` needs `Zygote.forkSystemServer`
   (native `nativeForkSystemServer` in libandroid_runtime), SELinux and
   binder. Not attempted yet.
3. **binder resmgr** still needs a launch context with
   `PROCMGR_AID_PATHSPACE`; the devuser shell lacks it and `__root` cannot
   execute our PIE (see session 81).
4. Graphics/HAL/container integration remains.

## Files changed

- `tools/a11-player/art/a11artprobe.c`: full boot classpath support;
  Zygote/ZygoteServer step modes; native shims for Log, SystemClock,
  SystemProperties, Trace, EventLog, Zygote; zygote/USAP socket setup;
  ZPROP diagnostics; `zygsteps` mode.
- `tools/a11-player/art/a11compat.c`: readdir/dirent translation,
  getsockopt/setsockopt, sysconf/passwd/stat/TLS/futex work from session 81.
- `tools/a11-player/art/run_zygote.sh`: full boot classpath, lazy-preload
  invocation, `-Xmx64m -Xms8m`.
- `tools/a11-player/art/patch_zygote_dex_inplace.py`: in-place
  `gcAndFinalize` patch with checksum/CRC updates.
- `tools/a11-player/art/out/jars/`: the full boot class path set and the
  patched `framework_inplace.jar`.
- `tools/a11-player/binder-resmgr/`: resmgr/client test additions from
  session 81.
