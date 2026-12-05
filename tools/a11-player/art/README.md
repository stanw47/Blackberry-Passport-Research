# A11 ART on QNX — probe + bionic compatibility layer

This directory carries the work that got the **real Android 11 `libart.so`**
running on the retail Passport (QNX 8.0), through `JNI_CreateJavaVM`.

## Status (session 79)

- `libart.so` + its full closure load on QNX (Android packed relocations
  unpacked to standard `DT_REL`, RELRO stripped, linker-only DSOs stubbed).
- JNI entry points resolve; `JNI_GetDefaultJavaVMInitArgs` executes.
- `JNI_CreateJavaVM` runs and passes the Android-root and page-size checks.
- The full A11 bootclasspath is staged and parsed.
- Remaining: individual bionic shim gaps (see
  `notes/session79-art-gate-on-qnx.md`), then the boot image and zygote.

## Layout

| file | purpose |
|---|---|
| `a11artprobe.c` | loads libart, patches GOTs, sets root/bootclasspath, samples faults |
| `a11compat.c` | bionic-sized pthreads, stat/mmap/sysconf/prctl/madvise, log hooks |
| `unpack_android_relocs.py` | APS2/RELR → standard ELF32 `DT_REL` |
| `fix_closure.py` | unpack + strip RELRO for every libart dependency |
| `stage_sysroot.py` | extract A11 libs/jars from the reconstructed image |
| `symbol_closure.py` | resolve libart's NEEDED/symbol closure before device time |
| `strip_relro.py` | remove `PT_GNU_RELRO` (QNX mishandles A11 RELRO) |
| `bb.py` | Passport QNX SSH helper (key at `%TEMP%/opencode/bb/bb_key8`) |

## Build

Host tests:

```
python symbol_closure.py F:\a11\sysroot .../ws1/build/libc.so
python unpack_android_relocs.py <in.so> <out.so>
python fix_closure.py F:\a11\sysroot out/fixed
```

Device binaries (ARM, QNX headers from `tools/qnx-sdk`):

```
arm-none-eabi-gcc -c -marm -mcpu=cortex-a7 -O2 -ffreestanding -fno-builtin -fPIC \
  -D__ARM__ -D__LITTLEENDIAN__ -D__QNXNTO__ -I <qnx-inc> a11compat.c -o a11compat.o
arm-none-eabi-ld -shared -z now -soname liba11compat.so \
  note.o a11compat.o -L stub -l:libc.so.3
```

The probe is compiled `-mthumb` (matches A11 callbacks) and linked:

```
arm-none-eabi-ld -pie -z now --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start \
  start_min.o note.o a11artprobe.o -L stub -L .../ws1/build \
  -l:libc.so.3 -l:libc.so -l:liba11compat.so
```

## Device run

```
cd /accounts/devuser/a11art
export LD_LIBRARY_PATH=$PWD/shim:$PWD/libs
export ANDROID_ROOT=$PWD/root
export A11_BOOTCLASSPATH=<colon list of jars/>
./a11artclean create
```

Modes: `getdef`, `create`, `creates` (10 s safe sampler), `slots` (unresolved
shim symbols), `dl <lib>`, `teststat`.

## Key lessons

- A11 ELF relocations are **Android packed**; QNX ignores them.  Unpack first.
- QNX's `pthread_*` are not bionic's: 8/8/48/12 vs 4/4/4/4 bytes.  Emulate.
- A11 libs bind libc symbols to QNX first; patch their **GOT/PLT** to the
  compat layer.
- `struct stat`, `mmap` flags/prot, and `sysconf` numbers also differ.
- `ANDROID_ROOT` is mandatory; otherwise ART logs
  `Failed to find default Android Root directory /system`.
