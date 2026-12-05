# Session 85 — RELR-only conversion, stubs, and the libandroid_runtime limit

Date 2026-10-31. Follows session 84 (packed relocations; libandroidfw loads).

## Converter fixes (verified)

Two defects in `fix_android_relocs.py` were found and fixed:

1. **RELR-only libraries were skipped.** Many graphics/HIDL libraries have
   only `DT_ANDROID_RELR` (no APS2).  The converter now:
   - decodes RELR and emits `R_ARM_RELATIVE` entries,
   - retags `DT_ANDROID_RELR -> DT_REL`, `DT_ANDROID_RELRSZ -> DT_RELSZ`,
     `DT_ANDROID_RELRENT -> DT_RELENT` when APS2 is absent.
2. **Segment extension overlapped trailing BSS.** Extending the last
   file-backed `PT_LOAD` across a trailing BSS `PT_LOAD` made QNX reject the
   load with `Not enough memory`.  The table now goes into a **new
   page-aligned `PT_LOAD`** created from the runtime-irrelevant `PT_NOTE`
   (fallback `PT_ARM_EXIDX`).

Runtime proof that QNX applies the converted table (`A11_RELRCHECK`, with
`libutils` constructors disabled):

```
RELRCHECK libutils.so base=22ad4000 off=150c0 val=22ae24d9
```

`0x22ae24d9 == base + 0xe4d9`, i.e. `init_array[0]` is finally relocated.

## Stubbing the libandroid_runtime closure

`make_stub_lib.py` generates a stub `.so` exporting every dynamic symbol of a
real library (functions `bx lr`, objects zero-filled).  Stubs now exist for:

- graphics: `libhwui`, `libui`, `libgui`, `libEGL`, `libGLESv1_CM`,
  `libGLESv2`, `libGLESv3`, `libvulkan`, `libnativewindow`, `libinput`
- media/camera: `libmedia`, `libmedia_helper`, `libmediametrics`,
  `libmediandk`, `libcamera_client`, `libcamera_metadata`,
  `libstagefright*`, `libcodec2_client`, `libaudioclient`,
  `libaudiofoundation`, `libaudiopolicy`, `libhardware_legacy`
- HIDL and storage: `libhidlbase`, `libincfs`, `libdataloader`
- `libpdfium` (its extracted ELF is truncated; a SONAME-only stub is used)

With stubs in `LD_LIBRARY_PATH` ahead of the real libraries, every one of
`libandroid_runtime`'s 69 direct `DT_NEEDED` entries loads **individually**
(`ldtest` mode):

```
ok=26 fail=2     # before incfs/dataloader were stubbed
ok=... fail=0   # after stubbing them
```

`libutils`' `DT_INIT_ARRAYSZ` is zeroed in `androidlibs`; its static
constructors otherwise deadlock on a mutex.

## Remaining blocker

Loading `libandroid_runtime.so` itself still returns
`Not enough memory`, even with all heavy dependencies stubbed and with the
converter verified.  It is not a single library: every direct dependency loads
alone, and pre-VM vs post-VM does not change the result.  The next suspects
are a cumulative QNX loader limit or one transitive dependency that misbehaves
only in the combined load.

Consequence: `AndroidRuntime::startReg(env)` (exported as
`_ZN7android14AndroidRuntime8startRegEP7_JNIEnv`) still cannot be called, so
the real ApkAssets/AssetManager/Resources natives remain unavailable.

## Current system_server state (verified unchanged)

```
SystemServer: Entered the Android system server!
No implementation found for long android.content.res.ApkAssets.nativeGetStringBlock(long)
    at android.content.res.ApkAssets.<init>(ApkAssets.java:292)
```

The resource layer now needs either:

1. the remaining loader-limit problem solved, or
2. a hand-written JNI layer over libandroidfw (AssetManager2).

## Files

- `fix_android_relocs.py` — RELR-only support + dedicated PT_LOAD placement
- `stage_android_closure.py` — closure staging (169 libs, 35.5 MiB)
- `make_stub_lib.py` — symbol-stub generator
- `out/androidlibs/` — regenerated 169-library closure
- `out/stubs/` — 28 graphics/media/HIDL stubs
- `ldtest` probe mode — loads one `A11_DLOPEN` list without creating a VM
- `A11_RELRCHECK=lib:sym:hexoff` — reads a runtime word to prove relocation
- `A11_REGRUNTIME=1` — dlopen libandroid_runtime + call startReg (blocked)

## Verified

- `sh run_zygote.sh zygote` still reaches `SystemServer: Entered ...` and then
  `nativeGetStringBlock`.
- `A11_DLOPEN=libandroidfw.so` → `DLOPEN ok`.
- Binder host tests: ALL PASS (18/18).
