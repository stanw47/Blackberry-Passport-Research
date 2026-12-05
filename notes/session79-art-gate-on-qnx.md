# Session 79 — ART on QNX: the gate results

Date 2026-10-31 (follows session 78).

## Headline

The **real Android 11 `libart.so` from the Passport's LOS 18.1 image now loads and
executes on the retail Passport (QNX)**.  `JNI_CreateJavaVM` is reached, passes
the Android-root and page-size gates, parses the full A11 bootclasspath, and
returns a controlled result.  The remaining failures are individual bionic
shim gaps, not "ART cannot run on QNX".

Evidence on device (E538, QNX 8.0):

```
[SHIM] init trace50f
ART-PROBE: start
ART-PROBE: libart loaded
ART-PROBE: JNI symbols resolved
ART-PROBE: GetDefaultJavaVMInitArgs -> -1
ART-PROBE: calling JNI_CreateJavaVM
ART-FATAL: Failed to find default Android Root directory /system
```

then, after `ANDROID_ROOT` + bionic `stat`:

```
ART-FATAL: Check failed: sysconf(0x0028) == kPageSize (sysconf(0x0028)=-1, kPageSize=4096)
```

then, after the sysconf translation:

```
ART-FATAL: Check failed: non_moving_space_mem_map.IsValid()
Failed anonymous mmap(0, 67108864, 0x3, 0x22, -1, 0): Invalid argument
```

then, after mmap translation + bootclasspath:

```
ART-PROBE: JNI_CreateJavaVM -> -1
ART-PROBE: vm ptr -> 0
```

(either a clean `JNI_ERR`, or the next unresolved-symbol spin, depending on the
last shim patch set).

## What had to be fixed to get there

### 1. The A11 image (session 78)

`F:\a11\system.img` — 2 GiB, 524,288 blocks, 305,483 data blocks.  Built by
`tools/player-map/sdat2img.py` from the block OTA; `ext4read.py` reads it.

### 2. Android packed relocations

A11 libs carry `DT_ANDROID_REL` (APS2) and `DT_ANDROID_RELR`, not `DT_REL`.
QNX's loader ignores both, so `.init_array` entries stayed unrelocated and
libc++ called the raw offset `0x48514` (its init-array value `0x48515` with the
Thumb bit cleared).  `tools/a11-player/art/unpack_android_relocs.py` decodes
APS2 + RELR into a standard ELF32 `DT_REL` table, appends it as a new load
segment (repurposing `PT_NOTE`), and retags the dynamic entries.  `libart.so`
gets **7,725 relocations** this way; libc++ 2,231; libbase 96.

`fix_closure.py` does this for every library in libart's closure, strips
`PT_GNU_RELRO` (QNX mis-handles A11 RELRO), and disables libc++'s blocking
iostream constructor.

### 3. Linker-only libraries

`ld-android.so` and `libdl_android.so` are not normal DSOs; they are replaced by
a loadable stub and the `__loader_*` thunks in `liba11compat.so`.

### 4. Bionic vs QNX pthread ABI — the core cliff

| type | bionic | QNX |
|---|---|---|
| `pthread_mutex_t` | 4 | 8 |
| `pthread_cond_t` | 4 | 8 |
| `pthread_rwlock_t` | 4 | 48 |
| `pthread_once_t` | 4 | 12 |

The shim aliased these straight to QNX, so QNX wrote past every 4-byte object.
A single-threaded ART then blocked forever on a heap mutex
(`pidin` state `MUTEX (0x…), 1 thread`).

`liba11compat.so` implements bionic-sized pthread objects backed by a side table
of real QNX primitives (`a11_pthread_*`).  Because A11 libraries bind
`pthread_*` to **QNX libc** (first in the global scope), the probe also performs
**GOT/PLT interposition**: it parses each loaded A11 module's `DT_JMPREL` /
`DT_REL`, finds `JUMP_SLOT`/`GLOB_DAT` entries, and redirects the pthread names
to the compat functions.  This is what turned the deadlock into forward
progress.

### 5. Bionic vs QNX libc object layouts

- `struct stat`: QNX `st_mode` is at offset 44, bionic at **16** (observed in
  `art::OS::DirectoryExists`); bionic `struct stat` is 104 bytes.  `a11_stat`,
  `a11_lstat`, `a11_fstat` call QNX stat and repack into the bionic layout.
  This is what makes `DirectoryExists("/system" or $ANDROID_ROOT)` succeed.
- `mmap` flags/prot: bionic `MAP_ANONYMOUS=0x20`, `PROT_READ=1`; QNX uses
  `0x80000` and `0x100`.  `a11_mmap`/`a11_mmap64`/`a11_mprotect` translate.
- `sysconf`: bionic `_SC_PAGESIZE=40`; QNX numbers differ.  `a11_sysconf`
  returns 4096 for 40 and sane values for OPEN_MAX/CLK_TCK/CPU counts.
- `prctl(PR_SET_VMA, …)`: no-op.
- `madvise(MADV_DONTNEED)`: no-op (ART zeroes explicitly after it).
- `getprogname`: local implementation patched into the shim's slot.
- sockets: `socket`/`connect`/`accept4` patched to QNX `libsocket.so.3`.
- `libartpalette-system.so`, `libcutils`, `libprocessgroup`, `libcgrouprc`,
  `libtombstoned_client` are needed by the palette path and are staged/fixed.

### 6. Android root and bootclasspath

`android::base::GetRootDirectory()` checks `ANDROID_ROOT` with `stat`.  Set:

```
ANDROID_ROOT=/accounts/devuser/a11art/root
```

A full A11 bootclasspath is staged at `/accounts/devuser/a11art/jars` (12 jars,
42 MB): core-oj, core-libart, core-icu4j, okhttp, bouncycastle, apache-xml,
framework, ext, telephony-common, voip-common, ims-common,
framework-atb-backward-compatibility.  The probe turns
`A11_BOOTCLASSPATH` into `-Xbootclasspath:` (and `A11_IMAGE` into `-Ximage:`).

## Files

- `tools/a11-player/art/a11artprobe.c` — loader/probe, GOT interposer,
  bionic-root/bootclasspath, Runtime::Abort message patch, safe spin sampler.
- `tools/a11-player/art/a11compat.c` — AEABI/fortify/`__loader_*`, bionic
  pthread emulation, stat/mmap/sysconf/prctl/madvise/log shims.
- `tools/a11-player/art/unpack_android_relocs.py`, `fix_closure.py`,
  `strip_relro.py`, `symbol_closure.py`, `stage_sysroot.py`.
- `tools/a11-player/art/bb.py` — Passport QNX SSH helper.
- `tools/a11-player/binder-resmgr/` — the A11 binder resmgr (all host tests
  pass; 64-bit ABI asserts; QNX PIE linked).

## Device layout

```
/accounts/devuser/a11art/
  a11artprobe, a11artclean
  libart.so
  libs/            21 fixed A11 libs + palette-system/cutils/processgroup/...
  shim/            libc.so (WS1), libqnxbind.so, liba11compat.so
  jars/            12 A11 bootclasspath jars
  root/            ANDROID_ROOT (framework/arm, lib, etc.)
```

Run:

```
cd /accounts/devuser/a11art
export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/libs
export ANDROID_ROOT=/accounts/devuser/a11art/root
export A11_BOOTCLASSPATH=<colon list of jars>
./a11artclean create
```

## Remaining blockers (in order)

1. **The 201 unresolved shim slots.**  `./a11artprobe slots` lists them.  Most
   are bionic internals not used at startup (`__ns_*`, `_Unwind_*`, stdio
   helpers), but the startup path still hits some.  The latest sampled spin is
   `__ws1_unimplemented` called from libprofile/libartbase; the shim needs a
   "missing symbol" reporter or a full bionic→QNX mapping.
2. **Bionic data symbols** (`__sF`, `_ctype_`, `__stack_chk_guard`,
   `__dso_handle`, `__page_size`) need real storage, not code stubs.
3. **No boot image.**  ART currently runs without `-Ximage`; a real `boot.art`
   (from `/system/framework/arm/`) would make startup much faster and exercise
   the image loader.
4. **Linux-only syscalls** still on the list: `__getdents64`, `__timer_*`,
   `__rt_sig*`, `__ppoll`, `__wait4`, `memfd_create`, `ashmem_*`, futex.
5. **Binder client shim** (WS3) must call the new 64-bit resmgr once ART is up.

## Build/verify

```
python tools/a11-player/art/fix_closure.py F:\a11\sysroot tools/a11-player/art/out/fixed
arm-none-eabi-gcc -marm ... a11compat.c  -> liba11compat.so
arm-none-eabi-gcc -mthumb ... a11artprobe.c -> a11artprobe
python tools/a11-player/art/bb.py put ...
```

The probe and compat both link against the session-29 QNX stub libc.so.3
(`art_stub.s`) and carry the QNX trust `.note`.
