# Session 87 — A11 system_server: resources, JNI natives, and the binder boundary

## Headline

`system_server` now gets all the way through resource setup and into
`ActivityThread.systemMain()`. The remaining blocker is a working binder /
ServiceManager: `BinderInternal.getContextObject()` aborts in the real
`libbinder` path, and returning `null` instead exposes the expected
`NullPointerException` from `ServiceManager.getIServiceManager()` when
`DisplayManagerGlobal` asks for the display service.

## What made resources work

1. **Staging**
   - `/accounts/devuser/a11art/root/framework/framework-res.apk`
   - `/accounts/devuser/a11art/lin/lineage-platform.apk`
   - `a11res.apk -> root/framework/framework-res.apk`
   - `li/lineage-platform.apk -> ../lin/lineage-platform.apk`

2. **Extraction fix** — the A11 ext4 image has a hole at logical block 3918
   of `framework-res.apk`. `tools/player-map/ext4read.py` now places extents
   by logical block and zero-fills holes. The correct APK is 41,872,128 bytes
   and passes `zipfile.testzip()`; the old 41,869,312-byte file was shifted
   and corrupt.

3. **Hardcoded APK paths** — `AssetManager.java` has:
   - `FRAMEWORK_APK_PATH = /system/framework/framework-res.apk`
   - `LINEAGE_APK_PATH = /system/framework/org.lineageos.platform-res.apk`

   `patch_framework_path.py` rewrites both dex strings in place to:
   - `/accounts/devuser/a11art/a11res.apk`
   - `/accounts/devuser/a11art/li/lineage-platform.apk`

   This breaks dex `string_ids` order, so `libdexfile.so`'s
   `DexFileVerifier::CheckInterStringIdItem` branch at `+0x2377a`
   (`bpl 0x2378a`, bytes `06 d5`) is patched to NOP (`00 bf`).

4. **Real `libziparchive.so`** — the runtime was using a 45,600-byte stub.
   The real 44,056-byte library is staged into `libs/`, `androidlibs/`, and
   `syslib/`. Without it every zip entry lookup returned garbage (uninitialised
   `ZipEntry` fields, bogus `mmap` ranges).

5. **Stub hygiene** — generated stubs no longer export libc++/C++ runtime
   symbols (`_Znwj`, `_ZNSt3__1…`, `__cxa_*`, `_Unwind_*`, …). They had been
   shadowing the real `operator new`, which returned its size argument
   (`new(48)` → `0x30`) and crashed every `std::string` copy. `_ZThn`/`_ZTv`
   thunks are kept because the runtime imports them.

6. **libandroidfw static init** — `kResourcesArsc` is a global
   `std::string` built by init function `libandroidfw+0x25dc8`; because we
   disable the library's `init_array` (constructor deadlock), the probe calls
   that one function manually (`a11_afw_init`). Without it the filename is
   empty and `FindEntry("")` reports “Invalid filename of length 0”, yielding
   an empty `LoadedArsc` and `No package ID 01`.

7. **`sysconf` page size** — `FileMap::create` uses
   `sysconf(_SC_PAGESIZE)`. Bionic and QNX use different `_SC_*` numbers, so
   unpatched calls returned 200112, producing unaligned
   `mmap(offset=…, length=…)` and `EINVAL`. `a11_sysconf` maps 39/40 → 4096;
   the probe re-runs `interpose_pthreads()` after late `dlopen`s and
   explicitly patches `libutils.so` (path names were truncated at 47 chars, so
   the generic map walk skipped it).

8. **Post-fork mutexes** — `a11_after_fork()` walks the bionic mutex table,
   frees entries not owned by the child's thread, and rebuilds condvars /
   rwlocks. `AFTERFORK me=1 reset=0 freed=13` on a clean child.

## JNI natives that are now registered (child, post-fork)

- `register_android_content_AssetManager`
- `register_android_content_res_ApkAssets`
- `register_android_content_res_Configuration`
- `register_android_content_StringBlock`  ← needed for string resources
- `register_android_util_Log`             ← StrictMode init needs `isLoggable`
- `register_android_util_EventLog`
- `register_android_os_Binder`            ← `Binder.getNativeBBinderHolder`

All return 0 with no pending exceptions. `register_android_os_Binder` also
registers the real `BinderInternal` / `BinderProxy` natives, replacing the
old parent-side fakes.

## Binder shim (first stage)

`liba11compat` now intercepts `open("/dev/binder")` (as does `__open_2`,
which is what `libbinder` actually imports) and returns a `/dev/null` fd
marked as the binder device. It also interposes `ioctl` and `mmap`:

- `BINDER_VERSION` → protocol 8
- `BINDER_SET_MAX_THREADS` / `BINDER_SET_CONTEXT_MGR` / `BINDER_THREAD_EXIT`
  → 0
- `BINDER_WRITE_READ` → parses the write command stream, advances
  `write_consumed`, and synthesises an empty `BR_REPLY` for every
  non-oneway `BC_TRANSACTION`
- `mmap(fd=binder, …)` → anonymous 1 MB mapping (libbinder's transaction
  window)

Observed:

```
BINDEREMU open path=/dev/binder fd=29
BINDERIOCTL req=c0046209 ret=0     # BINDER_VERSION
BINDERIOCTL req=40046205 ret=0     # SET_MAX_THREADS
BINDERMMAP len=1040384 -> 0x...
BINDERIOCTL req=40046205 ret=0     # BinderInternal.setMaxThreads
```

Then the real `BinderInternal.getContextObject()` **aborts** (SIGABRT, no
log message) before issuing any `BINDER_WRITE_READ`. All registration
functions return 0, so this is inside `IPCThreadState`/`BinderProxy`
creation. Overriding `getContextObject` with `null` lets `system_server`
continue until `DisplayManagerGlobal` asks `ServiceManager` for the display
service, confirming the rest of `createSystemContext()` is functional.

## Next steps (binder)

1. Fix or bypass the abort in `getContextObject`:
   - Likely `IPCThreadState` construction / `pthread_setspecific` /
     `BinderProxy` creation. Instrument `pthread_key_create`,
     `pthread_setspecific`, and `__cxa_throw` to identify the exact call.
   - Alternatively create a BinderProxy by hand (`BinderProxy` private
     constructor + `mObject` = a real `BpBinder*`) and return it from a
     replacement `getContextObject`.
2. Implement ServiceManager transactions in `binder_emu_write_read`
   (addService/getService/checkService/listServices), with a name→node table.
3. Add real transaction routing (BR_TRANSACTION delivery to the owning
   thread, BC_REPLY, node/handle refs, death notifications) — the
   `tools/a11-player/binder-resmgr/binder_core.c` walker is the starting
   point.
4. Then continue `SystemServer.startBootstrapServices()`.

## Repro

```
cd /accounts/devuser/a11art
A11_REG_ASSETS=1 sh run_zygote.sh zygote
```

Watch for:
- `Entered the Android system server!`
- `BINDEREMU ...`
- either progress into system services or the next JNI/exception.

## Files touched this session

- `tools/player-map/ext4read.py` — hole-aware extents
- `tools/a11-player/art/patch_framework_path.py` — new
- `tools/a11-player/art/a11artprobe.c` — AFW init, late interpose,
  offset-aware maps (reverted to simple bases), explicit libutils patch,
  registrations, binder tracing, crash pause, wider stack dump
- `tools/a11-player/art/a11compat.c` — path redirects, sysconf, owner-tracked
  mutexes + `a11_after_fork`, binder open/ioctl/mmap emulation
- `tools/a11-player/art/make_stub_lib.py` — C++ runtime symbol filter
- `tools/a11-player/art/run_zygote.sh` — optional resttest.jar
- `RestTest.java`, `out/resttest.jar` — resource lookup test
- device staging: real `libziparchive.so`, patched `libdexfile.so`,
  patched `framework.jar`, deflated `framework-res.apk`,
  `org.lineageos.platform-res.apk`, `a11res.apk`, `li/...`
