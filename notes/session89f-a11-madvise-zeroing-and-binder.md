# Session 89f — the kResolving CHECK was stale heap: ART's MADV_DONTNEED assumption

## Headline

The deterministic `CHECK_EQ(ClassStatus::kNotReady, klass->GetStatus())`
failure was **not a class-linker race**. It was stale heap data: ART's
concurrent-copying GC recycles region-space pages with
`madvise(MADV_DONTNEED)` and assumes the pages read back as zero. QNX treats
`madvise` as a hint, and our shim returned success without zeroing. The
fresh `mirror::Class` therefore kept an old string where `status_` should
be, and its top nibble happened to be 6 (`kResolving`).

With that fixed, the GC completes and system_server reaches ActivityManager,
UserManager and Watchdog startup.

## Evidence

Instrumented `ClassLinker::SetupClass` entry with a near-libart trampoline.
The failing call printed:

```
SCPROBE tid=1 n=4358 klass=1b0c0010 st=6 raw=6363612f lock=00000000
        klk=6fd305d0 cidx=1571 acc=00000000 def=26c443bc dex=10d9cb48
```

- `raw = 0x6363612f` is little-endian ASCII `"/acc"`.
- The class object itself was valid (`klk` pointed at `java.lang.Class`,
  which self-references at offset 0), and `class_size_` at `+0x48` was
  `0x78`.
- The next heap allocation began exactly at `klass + 0x70`; its first
  bytes were `"/accounts/devuser/a11art/conscrypt.jar"`. `status_` lives at
  `+0x70` (the 4 most-significant bits of the packed status word), so the
  status read crossed into the neighbouring allocation.

The class initializer is the other half of the trap:

`runtime/mirror/class-inl.h:918`:

```cpp
inline void Class::InitializeClassVisitor::operator()(ObjPtr<Object> obj, ...) {
  klass->SetClassSize(class_size_);
  klass->SetPrimitiveType(Primitive::kPrimNot);
  klass->SetDexClassDefIndex(DexFile::kDexNoIndex16);
  klass->SetDexTypeIndex(dex::TypeIndex(DexFile::kDexNoIndex16));
  klass->SetField32<...>(ObjectSizeAllocFastPathOffset(), max_uint32);
}
```

There is **no memset** and `status_` is never initialized. ART relies on
freshly allocated memory being zero. Region-space recycling clears pages
with:

`libartbase/base/mem_map.cc:1222` (`ZeroAndReleasePages`):

```cpp
if (!kMadviseZeroes || page_begin >= page_end) {
  std::fill(mem_begin, mem_end, 0);
} else {
  ...
  CHECK_NE(madvise(page_begin, page_end - page_begin, MADV_DONTNEED), -1);
  ...
}
```

`MemMap::MadviseDontNeedAndZero()` has the same shape (`if (!kMadviseZeroes)
memset(...)`). The build has `kMadviseZeroes = true` (Android/Linux), so both
skip their memset. Our `a11_madvise()` was a pure no-op returning 0. On
Linux that returns zero pages; on QNX it leaves the old bytes.

The Monitor crash from earlier sessions (`Monitor::TryLock` with a bogus
`Monitor*`) was the same corruption: a recycled object's lock word was
stale, producing an invalid monitor pointer (e.g. `0x3206c610`, an unmapped
hole below the `resources.arsc` mapping).

## Fix

Patch the two `libartbase.so` functions to do the memset that ART would do
if `kMadviseZeroes` were false. Both are dynamic exports:

| Symbol | Offset |
|---|---|
| `art::ZeroAndReleasePages(void*, unsigned int)` | `0x1dda0` |
| `art::MemMap::MadviseDontNeedAndZero()` | `0x1ce14` |

The hooks live in `a11artprobe.c` (`a11_zrp_hook`, `a11_mdnz_hook`,
`install_flat_hook`, `install_artbase_zero_hooks`). MDNZ reads the MemMap's
`base_begin_` at `+0x14` and `base_size_` at `+0x18` (verified from the
function's own disassembly).

`a11_madvise()` in `a11compat.c` is back to a hint-only no-op; the generic
madvise path is unsafe because ART's ranges can overlap stacks or
read-only/file-backed maps.

### Stub pitfall (cost two runs)

The "call and return" trampoline must keep its literal **out of the
fall-through path**:

```
0x00 push.w {r0-r3,r12,lr}
0x04 ldr.w  r12,[pc,#0x0c]   ; literal at +0x14
0x08 blx    r12
0x0a nop
0x0c pop.w  {r0-r3,r12,lr}
0x10 bx     lr
0x12 nop
0x14 .word  hook
```

An earlier layout put the literal at `+0x0c`; execution fell into it after
the hook returned and executed the hook address as code (clobbering `r4`,
crashing at `ConcurrentCopying::InitializePhase+0xf0` with `r4 == 0`).
`install_flat_hook` now also verifies the target prologue and refuses to
re-patch an already-patched entry.

## Result

`bash zy354.txt`:

```
Explicit concurrent copying GC freed 71039(5533KB) AllocSpace objects,
    6(292KB) LOS objects, 49% free, 2589KB/5179KB, paused 1ms total 205ms
UserManagerService: Checking that all system packages are whitelisted.
...
SystemServerTiming: StartUserManagerService
SystemServerTiming: SetSystemProcess
FAKESM add activity com.android.server.am.ActivityManagerService@fb38506
SystemServerTiming: InitWatchdog
```

No `ART-FATAL`, no `Check failed`, no `kResolving` and no Monitor crash.

## New blocker: Java Binder with null native mObject

The next fault is in the native binder bridge, not ART:

```
pc=7846bb34 libutils.so+0xbb34   RefBase::weakref_type::attemptIncStrong+0x8
lr=78b61ff5 libandroid_runtime.so+0xc4ff5
r4=0, fault addr=4
```

`libandroid_runtime` at `0xc4fc8` is the `JavaBBinderHolder` path of
`android::ibinderForJavaObject()`. It fetched a Java `Binder`'s `mObject`
field (a `JavaBBinderHolder*`) as null and called
`attemptIncStrong(null)`. This happens immediately after
`SystemServerTiming: InitWatchdog`, i.e. around
`context.registerReceiver(new RebootSystemReceiver(), ...)`, which marshals
a fresh `IIntentReceiver.Stub` through `Parcel.writeStrongBinder`.

Likely causes to check next:

1. `android_os_Binder_init` not executing for that object (native not
   registered in the child, or `Binder.<init>` not calling `init()`), so
   `mObject` stays 0.
2. `gBinderOffsets.mObject` pointing at the wrong field.
3. The object is created before the child's JNI registration and its
   `mObject` is not inherited/valid.

Cheapest next probe: override `android.os.Binder.init()` in the child with
a C wrapper that calls the original `Java_android_os_Binder_init`, logs the
Java object and the `mObject` value it stores, then returns.

## Device state

- `a11artprobe` rebuilt with the `SetupClass` probe and the two libartbase
  zeroing hooks; deployed.
- `shim/liba11compat.so` from this session deployed (`a11_madvise` no-op,
  optional anon tracking helpers present but unused).
- probe stopped; no `scbad.txt`; `/apex` and the boot image path unchanged.
- Latest run log: `out/zy354.txt`.
