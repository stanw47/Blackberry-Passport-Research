# Session 84 — Android packed relocations and libandroidfw on QNX

Date 2026-10-31. Device: Passport E538, QNX 8.0. Follows session 83
(system_server fork; blocked at `ApkAssets.nativeLoad`).

## Headline

The resource blocker is no longer "ApkAssets has no native": the real
`libandroidfw.so` now **loads on QNX** after converting Android packed
relocations, `system_server` builds `ApkAssets`, and the next missing native
is `ApkAssets.nativeGetStringBlock(J)J`.

```
SystemServer: Entered the Android system server!
No implementation found for long android.content.res.ApkAssets.nativeGetStringBlock(long)
    at android.content.res.ApkAssets.<init>(ApkAssets.java:292)
    at android.content.res.ApkAssets.loadFromPath(ApkAssets.java:140)
    at android.content.res.AssetManager.createSystemAssetsInZygoteLocked(AssetManager.java:240)
    at android.content.res.Resources.<init>(Resources.java:338)
    at com.android.server.SystemServer.createSystemContext(SystemServer.java:699)
```

## The packed-relocation blocker

Stock Android 11 libraries keep dynamic relocations in **Android packed**
sections:

- `DT_ANDROID_REL` / `DT_ANDROID_RELSZ` (APS2, lld's grouped SLEB128 stream)
- `DT_ANDROID_RELR` / `DT_ANDROID_RELRSZ` (RELR-style relative bitmap)

QNX 8.0's `ldqnx` applies **neither**.  Evidence:

- `libutils.so`'s `init_array[0]` is the addend `0xe4d9`; after loading, the
  runtime word read back as `0x0000e4d9` (not `base+0xe4d9`) and the process
  jumped to `0xe4d8`.
- `libart.so` *appeared* to work only because some of the checked words also
  appear in its APS2 stream; its `DT_ANDROID_RELR` entries (including its own
  init_array) are the same format QNX ignores.

### Fix: `tools/a11-player/art/fix_android_relocs.py`

- decodes APS2 exactly like bionic's `AndroidRelocationIterator`
  (group flags: `GROUPED_BY_INFO`, `GROUPED_BY_OFFSET_DELTA`,
  `GROUPED_BY_ADDEND`, `HAS_ADDEND`; offsets and addends are deltas,
  **r_info is absolute** when not grouped — this was the first decoder bug);
- decodes RELR (explicit base words + 31-bit bitmaps);
- emits a single standard ARM `Elf32_Rel` table: APS2 entries keep their
  `r_info`, RELR entries become `R_ARM_RELATIVE`;
- appends the table at EOF, extends the last `PT_LOAD` to cover it, retags
  `DT_ANDROID_REL→DT_REL` / `DT_ANDROID_RELSZ→DT_RELSZ`, and zeroes
  `DT_ANDROID_RELRSZ`;
- preserves ELF layout otherwise (no section rewrite).

`stage_android_closure.py` walks `DT_NEEDED` from the image and applies the
converter to every staged library.

## Results

- `libandroidfw.so` with its closure (11 libs) now loads:
  `DLOPEN ok libandroidfw.so`, and `JNI_CreateJavaVM` still succeeds.
- `libutils.so` needed its constructors disabled (`DT_INIT_ARRAYSZ = 0`) to
  avoid a mutex deadlock in its static initializers; not needed for
  AssetManager.
- `libandroid_runtime.so` has a **169-library, 35.5 MiB closure**.  Loading it
  even before VM creation fails with `Not enough memory`,
  including after replacing `libhwui.so` with an auto-generated symbol stub
  (`make_stub_lib.py`).  Loading its 69 direct `DT_NEEDED` entries one by one
  reaches 10 libraries and then crashes inside a tail library; the exact
  mapping/VM limit and the failing member are still unidentified.
- `startReg` is exported (`_ZN7android14AndroidRuntime8startRegEP7_JNIEnv`)
  and is the intended future entry point: if the runtime library can be
  loaded, it registers the entire android.* JNI table with one call.

## Current system_server state

`ApkAssets.nativeLoad`/`nativeDestroy` are registered in the probe with a
placeholder handle, so `Resources` construction proceeds into the real
`ApkAssets` constructor and stops at `nativeGetStringBlock`.  Real resource
support needs either:

1. the full `libandroid_runtime` JNI table (blocked on the 169-lib load), or
2. a hand-written JNI layer over `libandroidfw` implementing ApkAssets +
   AssetManager2 + Resources lookups.

## Files

- `tools/a11-player/art/fix_android_relocs.py` — APS2/RELR → DT_REL converter
- `tools/a11-player/art/stage_android_closure.py` — closure staging
- `tools/a11-player/art/make_stub_lib.py` — stub .so generator
- `tools/a11-player/art/out/syslib/` — converted libandroidfw closure
- `tools/a11-player/art/out/androidlibs/` — 169-lib libandroid_runtime closure
- `tools/a11-player/art/out/stubs/` — symbol stubs (libhwui)
- `run_img.sh` / `run_zygote.sh` now search
  `shim:stubs:libs:androidlibs:syslib`
- Probe diagnostics: `A11_DLOPEN`, `A11_RELRCHECK`, `A11_REGRUNTIME`,
  `A11_SLOTWATCH`.

## Verified state

- `sh run_zygote.sh zygote`: Zygote accepts connections, child forks,
  `SystemServer: Entered the Android system server!`, then the
  `nativeGetStringBlock` UnsatisfiedLinkError above.
- `A11_DLOPEN=libandroidfw.so sh run_img.sh create`: `DLOPEN ok`, JNI OK.
- Binder host tests unchanged: ALL PASS (18/18).
