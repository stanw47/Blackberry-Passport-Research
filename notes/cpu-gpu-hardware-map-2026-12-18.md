# CPU, GPU, driver and firmware map - BlackBerry Passport (BB10/QNX)

**Device covered:** `BLACKBERRY-E538`, Passport SQW100-1 (Windermere EMEA Rev 05),
BB10 10.3.3.3216, QNX 8.0, Qualcomm MSM8974AA *(Snapdragon 801)*.
**Also in this unit:** 3 GB RAM, Adreno 330 GPU (`Oxili` / a3xx), Adreno 330
microcode, Qualcomm Krait 400 CPU, QNX graphics stack, and Android 4.3
compatibility runtime.

**Snapshot date:** 2026-12-18. Hardware facts, paths, firmware versions, sizes
and command syntax are stable; live values such as running process IDs are
examples from that date.

**Purpose:** one place to answer, for the Passport's CPU, GPU, graphics stack
and boot firmware:

1. What silicon / block is it?
2. What QNX files, device nodes, libraries, microcode and processes expose it?
3. How do I inspect it safely from SSH or Term49?
4. How do I use or probe the GPU / graphics stack from QNX?
5. What is known, what is not exposed, and what must not be written?

This note complements `notes/wireless-radio-map-2026-12-17.md` and the current
handoff in `notes/HANDOFF-2026-12-13.md`. It records hardware/driver/firmware
facts only; it does not describe installing or running any userland.

---

## 0. The short version

| Block | Silicon / identification | QNX exposure | Best entry point |
|---|---|---|---|
| **CPU** | Qualcomm **MSM8974AA** Snapdragon 801, 4x **Krait 400**, ARMv7-A, 32-bit, NEON/VFPv3 | QNX ARMv7 kernel, `/proc/cpuinfo`, `uname`, `pidin` | `uname -a`, `cat /proc/cpuinfo`, `pidin` |
| **CPU boot firmware** | PBL mask ROM -> SBL1/2/3 -> TZ (QSEE), RPM, APPSBL (LK/aboot) | `/dev/emmc/boot0`, `/dev/emmc/boot1`; dumps in `recon/` | read-only analysis of MBN/ELF32 ARM images |
| **GPU** | Qualcomm **Adreno 330** (`Oxili`, a3xx, `0x03030000`), 3D core | QNX **GSL/KGSL** stack, `/dev/kgsl-3D`, `/dev/kgsl-control`, Screen/EGL/GLES | EGL/GLES via `GRAPHICS_ROOT=/base/usr/lib/graphics/qc`; `GSLKernel-A330.so` |
| **GPU microcode** | `pm4_microcode_a330_0_43.fw` (9,220 B), `pfp_microcode_nrt_a330_0_20.fw` (2,212 B) | loaded by `GSLKernel-A330.so` at GPU start | static firmware inspection; do not redistribute |
| **2D blitter** | Adreno C2D 3xx (`c2d30-a3xx.so`) | `/dev/c2d-control`, `/dev/blitter`, `c2d-dlls` | `c2d30.so`, `libGSLUser.so` |
| **GPU memory / MMU** | GPUMMU + IOMMU (`/dev/smmu`), OCMEM (`/dev/ocmem`), pmem | `/dev/smmu`, `/dev/ocmem`, `/dev/preservedmem`, client libraries | `libsmmu_client.so`, `libocmem_client.so`, `libpmem_client.so` |
| **Shader compiler** | `sc-a3xx.so` (LLVM-based, "Adreno300-SC" / Oxili) | user-space library loaded by EGL/GLES stack | static strings/symbols; no standalone CLI known |
| **OpenCL / Vulkan** | Adreno 330 supports OpenCL per Qualcomm spec; **no OpenCL runtime is installed on this BB10 image** | none found in QNX `/base/usr/lib` or Android `/system/lib` | not exposed; `egl14.so` only has OpenCL event-observer extension hooks |

**Golden rules**

- **This is hardware reading, not a flashing guide.** Never write
  `/dev/emmc/boot0`, `boot1`, `radio0`, `os0`/`os1`, `nvram0` or RPMB for
  diagnostics.
- **Root is explicit.** `/dev/swinfo`, raw boot partitions and raw GPU probing
  need root through `/base/bin/__root` (or the existing root cmdsrv session).
  A Term49 prompt is not automatically root.
- **Set `GRAPHICS_ROOT` for standalone EGL/GLES.** Without it EGL init fails
  with `eglGetDisplay failed err=0x3001` (see section 6).
- **Do not copy vendor firmware/library blobs into public repositories.** The
  files under `/base/usr/lib/graphics/qc/` are Qualcomm/BlackBerry vendor
  binaries; pull them only to a temporary analysis area and remove them when
  done.
- **No OpenCL/Vulkan libraries are installed.** `sc-a3xx.so` contains compiler
  infrastructure strings, not a GPU compute runtime.
- **The GPU is a coprocessor, not a CPU.** It runs Adreno command streams and
  shader kernels; it has no ARM ELF loader, Linux syscall layer or AArch64 mode.
  See section 7.
- **Read-only first.** `cat`, `ls`, `pidin`, `ntoarm-*` tools and a 16x16 EGL
  pbuffer probe are non-destructive.

---

## 1. Access: SSH, Term49, root bridge

### 1.1 SSH / Term49 and root

The same access setup as the wireless radio map applies:

- Phone USB NCM is `169.254.0.1`, SSH user `devuser`.
- Root bridge: `/base/bin/__root` (setuid/setgid, world executable);
  `/var/rootdata/use.root` exists on this phone.
- Run root commands from a script piped into it:

```sh
cat > /accounts/1000/shared/misc/hw_check.sh <<'EOF'
#!/bin/sh
export PATH=/proc/boot:/base/bin:/base/sbin:/base/usr/bin:/base/usr/sbin:/bin:/usr/bin:/sbin:/usr/sbin
uname -a
cat /proc/cpuinfo
ls -la /dev/emmc
EOF
/base/bin/__root < /accounts/1000/shared/misc/hw_check.sh
```

QNX shell notes (confirmed on this unit):

- The root shell is QNX `ksh`; it is not Linux bash.
- `head`, `tr`, `curl`, `wget`, `python`, `python3`, `openssl`, `nc`, `telnet`
  are absent from the base PATH. Use `cat`, `tail`, `/base/usr/bin/grep`,
  `/bin/sed`, `awk`, `sort`, `/base/usr/bin/find`, `pidin`, `/base/usr/bin/sleep`.
- `id`, `whoami` and `$UID` are unreliable in QNX root `ksh`; verify root by
  running a root-only operation.
- If a command hangs because of `| head`, that is why: `head` does not exist.
  Use `/bin/sed -n '1,80p'`.

### 1.2 Copying files off the phone for static analysis

The QNX rootfs is read-only/trust-protected for normal users. To copy a
vendor library or firmware blob for offline analysis:

```sh
# as root (via /base/bin/__root or cmdsrv)
mkdir -p /accounts/1000/shared/misc/lpdeploy/re
cp -f /base/usr/lib/graphics/qc/asic_8974/GSLKernel-A330.so \
      /accounts/1000/shared/misc/lpdeploy/re/
chmod 644 /accounts/1000/shared/misc/lpdeploy/re/GSLKernel-A330.so
```

Then `scp` from the host as `devuser`. Delete the staging directory when done.
Do the same for firmware, libraries, or ELF bootloader dumps.

Host-side analysis tools used for this map:

- QNX NDK binutils: `ntoarm-readelf.exe`, `ntoarm-nm.exe`,
  `ntoarm-strings.exe`, `ntoarm-objdump.exe` (under
  `C:\bb\qnx-host\usr\bin`).
- Python 3 with `pyelftools` and `capstone` for ELF headers, symbols, strings,
  and disassembly.
- Kernel source reference tree:
  `C:\bb\src\android_kernel_blackberry_msm8974-lineage-18.1`.

### 1.3 Compiling a QNX probe

Native QNX tools compile with the repo's wrapper (run from Git Bash/WSL-like
shell on Windows):

```sh
export QNX_HOST=C:/bb/qnx-host
export QNX_TARGET=C:/bb/qnx-target
export PATH=/usr/bin:/c/bb/qnx-host/usr/bin:$PATH
/c/bb/src/linux-player/qnx-gcc -std=gnu99 -O2 glinfo.c -o glinfo \
    -lEGL -lGLESv2 -lscreen
```

The source for the EGL/GLES probe used in this note is `tools/gpu/glinfo.c`.
Copy the binary through shared storage to `/var/rootdata/` (or another trusted
path), `chmod 755`, and run with the environment shown in section 6.2.

---

## 2. CPU hardware

### 2.1 Identification

Live output from this unit:

```text
$ uname -a
QNX BLACKBERRY-E538 8.0.0 2018/02/21-10:54:19EST \
  MSM8974AA_ES1.1_PVS14SB1_WINDERMEREEMEA_Rev:05 armle

$ cat /proc/cpuinfo
Processor       : ARMv7 Processor rev 4 (v7l)
processor       : 0
BogoMIPS        : 162.54
processor       : 1
BogoMIPS        : 162.54
processor       : 2
BogoMIPS        : 162.54
processor       : 3
BogoMIPS        : 162.54

Features        : swp half thumb fastmult vfp edsp thumbee neon vfpv3
CPU implementer : 0x51
CPU architecture: 7
CPU variant     : 0x0
CPU part        : 0x00f
CPU revision    : 4

Hardware        : BlackBerry
Revision        : 0102
Serial          : 0000bb10
```

Interpretation:

- **MSM8974AA / Snapdragon 801**: 4x Qualcomm **Krait 400** cores, 28 nm,
  ARMv7-A compatible, 32-bit ARM (`armle`).
- **CPU implementer `0x51`** = Qualcomm; **part `0x00f`** = Krait; architecture
  field `7` = ARMv7.
- **Features** include Thumb/ThumbEE, NEON, VFPv3; no ARMv8/AArch64 feature
  bits exist on this core.
- **Instruction set:** ARMv7-A 32-bit (A32/T32), NEON/Advanced SIMD, VFPv3.
  There is no AArch64 execution state, no 64-bit GPR file, and no AArch64
  exception model in Krait 400.
- **Memory bus** on Snapdragon 800/801 is two 32-bit LPDDR3 channels = a
  64-bit aggregate memory bus. That is board memory width, not a 64-bit CPU.

Quirk: on this build `/proc/version` reports a Linux-style compatibility string
(`Linux version 3.2.41-QNX (android-player@blackberry.com) ...`) from the
Android-4.3 compatibility view, while `uname -a` and `/base/etc/os.version`
identify QNX/BB10. Use `uname -a` for OS identity and `/proc/cpuinfo` for CPU
identification; do not infer an OS from `/proc/version` alone.

### 2.2 What the CPU exposes to software

- Standard QNX/Screen apps run as 32-bit ARM processes.
- `/proc/cpuinfo` is readable by any user.
- `/dev/swinfo` is a root-only QNX device node (mode `nrw------- root nto`);
  treat it as a status/diagnostic device, not a writable configuration surface.
- QNX power/backlight/standby status lives in PPS:
  `/pps/services/power/*`, `/pps/services/backlight/*`,
  `/pps/services/backlight/display0/state`,
  `/pps/services/backlight/keypad0/state`.
- There is no Linux-style `/sys/devices/system/cpu/...` cpufreq tree on QNX.
  CPU clock/voltage management is inside the QNX power/thermal services and
  the Android-player/Linux-side kernel source, not a user `scaling_governor`
  file.
- The device's Android-4.3 runtime has its own 32-bit ARM `/system`; it also has
  no 64-bit ABI or 64-bit libraries.

### 2.3 CPU kernel source in the repo

`C:\bb\src\android_kernel_blackberry_msm8974-lineage-18.1` is a Linux kernel
tree for the MSM8974 Passport platform. It is useful as documentation for the
hardware blocks even though the running BB10 OS is QNX:

| Area | Files | What they describe |
|---|---|---|
| Krait CPU clock/regulator | `arch/arm/mach-msm/clock-krait-8974.c`, `clock-krait.c`, `clock-krait.h`, `krait-regulator.c`, `krait-regulator-pmic.c` | Krait PLL/clock, regulator and power-collapse control |
| Krait L2 / SCM | `arch/arm/mach-msm/msm-krait-l2-accessors.c`, `krait-scm.c`, `scm.c`, `scm-boot.c` | L2 accessors, secure-channel calls, boot helpers |
| Platform / DTS | `arch/arm/boot/dts/msm8974.dtsi`, `msm8974pro*.dtsi`, `msm8974-gpu.dtsi`, `msm8974pro-pm*.dtsi` | CPU/GPU/IOMMU/regulator/clock topology |
| GPU / KGSL | `drivers/gpu/msm/` | Adreno 3xx/4xx driver, registers, IOMMU/GPUMMU, command stream |
| Android binder / power | `drivers/staging/android/`, `drivers/power/`, `drivers/thermal/` | Reference for the Android 4.3 player side |

The tree is `arch/arm` (32-bit ARMv7) code for MSM8974; it is a reference for
register-level behavior, not the QNX kernel that is executing on the phone.

---

## 3. CPU boot chain and firmware

### 3.1 eMMC boot partitions and dumps

QNX exposes the eMMC hardware partitions and user-area partitions under
`/dev/emmc`:

```text
/dev/emmc/boot0       hardware boot0, ~4 MiB (SBL1/SBL2/SBL3/TZ/RPM/APPSBL area)
/dev/emmc/boot1       hardware boot1, ~4 MiB (backup / boot area)
/dev/emmc/os0, os1    BB10 OS slots
/dev/emmc/uda0        user data area / DOS partitions
/dev/emmc/user0       user partition
/dev/emmc/radio0      modem/radio partition
/dev/emmc/nvram0      NV/NVRAM partition
/dev/emmc/rpmb0       RPMB replay-protected memory
/dev/emmc/cal_work0, dmi0  calibration / DMI areas
```

Existing read-only dumps already in this repo (use local copies when
possible; do not pull new raw partitions without a reason):

- `recon/dumps-passport/bb0_full.bin` — 4,194,304 B (boot0 dump)
- `recon/dumps-passport/bb1_full.bin` — 4,194,304 B (boot1 dump; blank in
  the captured file)
- `recon/dumps-passport/os0_8M.bin` — 8 MiB OS slot head
- `recon/passport-android-dump/emmc-full-backup/bootarea/boot0.img` /
  `boot1.img` — boot area images (`boot0.img` starts with an EFI GPT header,
  `EFI PART`, 4,193,792 B)
- `recon/bootloaders-imggen/imggen/` — extracted Passport/MSM8974 bootloader
  files: `sbl1.mbn`, `sbl1r.mbn`, `stage1.mbn`, `stage2.mbn`, `stage3.mbn`,
  `tz.mbn`, `rpm.mbn`, `aboot.mbn`, `sdi.mbn` plus partition table images.

**Do not write these partitions.** OS-side writes to boot0 are blocked by
the filesystem/controller (`EROFS`); the signed boot chain and fuse checks are
there for a reason. For hardware documentation, read the existing dumps or
copy partitions read-only.

### 3.2 Bootloader / firmware dissection

All boot components are **32-bit ARM** (or raw signed QCOM MBN containing
32-bit ARM code). None is AArch64.

| File | Size | Format / entry | Role and notable strings |
|---|---:|---|---|
| `sbl1.mbn` | 1,048,576 B | Raw QCOM MBN (`d1 dc 4b 84 34 10 d7 73 ...`) | SBL1: early clocks/DDR/security setup; `boot_pbl_v1.c`, `sbl1_mc.c`, `bbss_insecure`, `Signal PBL to Jump to RPM FW`, secure-boot fuse strings |
| `sbl1r.mbn` | 327,680 B | Raw MBN | Backup/recovery SBL image; same SBL/MSM8974 strings |
| `stage1.mbn` | 131,072 B | Raw MBN | First-stage loader that authenticates/loads SBL; strings `SBL authentication failed`, `BB Root CA (secure)`, `BB Attestation CA (secure)` |
| `stage2.mbn` | 327,680 B | Raw MBN | SBL2-style boot stage; `sbl1_mc.c`, `boot_pbl_v1.c`, RPM sync/bootcount strings |
| `stage3.mbn` | 2,432 B | **ELF32, `EM_ARM`**, entry `0xfe800000` | PBL flash/MC application (`pbl_flash.c`, `pbl_mc.c`) |
| `tz.mbn` | 524,288 B | **ELF32, `EM_ARM`**, entry `0xfe810000` | Qualcomm QSEE / TrustZone secure-world image; XPU, I2C, secure services strings |
| `rpm.mbn` | 262,144 B | **ELF32, `EM_ARM`**, entry `0x100091` | RPM resource/power manager; PM8941/PMA8084, clock/bus votes; ARM32 ELF |
| `aboot.mbn` | 342,264 B | Raw MBN (Little Kernel / LK) | Applications bootloader / fastboot; `target/msm8974/init.c`, `platform/msm8974/acpuclock.c`, panel/backlight strings |
| `sdi.mbn` | 11,656 B | Raw MBN | Secure debug image / SDI support |

Chain of execution on a normal boot:

```text
PBL (mask ROM in MSM8974; not in eMMC dumps; immutable)
  -> SBL1 (sbl1.mbn; clocks, DDR, security fuse checks)
  -> SBL2/SBL3 (stage2/sbl1r-style; loads TZ/RPM/APPSBL)
     -> TZ   (tz.mbn, QSEE secure world, ELF32 ARM)
     -> RPM  (rpm.mbn, resource/power manager, ELF32 ARM)
     -> APPSBL/aboot (aboot.mbn, LK fastboot/boot menu)
        -> BB10 OS or Android-player boot path (per device setup)
```

Important points:

- `sbl1.mbn`'s `SHA256 block transform for ARMv4/NEON/ARMv8, CRYPTOGAMS`
  string is from the OpenSSL SHA-256 assembly source. It lists implementations
  the source supports; the actual executable is still ARM32 code on this
  device. It is not an ARMv8/AArch64 image.
- PBL is internal mask ROM; there is no x86-style user-patchable microcode file
  for Krait 400. The CPU's ARMv7 decoder/register file is fixed hardware.
- The signed SBL/TZ/RPM/APPSBL images configure clocks, power, security,
  memory and boot policy. They do not add instruction-set modes.

### 3.3 Inspecting bootloader files safely

On the host (using local dump copies):

```powershell
# ELF32/ARM headers and entries
C:\bb\qnx-host\usr\bin\ntoarm-readelf.exe -h bootloaders-imggen\imggen\tz.mbn
C:\bb\qnx-host\usr\bin\ntoarm-readelf.exe -h bootloaders-imggen\imggen\rpm.mbn
C:\bb\qnx-host\usr\bin\ntoarm-readelf.exe -h bootloaders-imggen\imggen\stage3.mbn

# readable strings (PATH/elf marker text is sparse in signed images)
C:\bb\qnx-host\usr\bin\ntoarm-strings.exe -n 8 bootloaders-imggen\imggen\sbl1.mbn |
  Select-String -Pattern 'SBL|PBL|fuse|secure|RPM|8974|burst'
```

Raw MBN files start with a QCOM header (not an ELF header); `readelf` will
report "Not an ELF file" for them. Their component ELF images and strings can
still be inspected with a hex dump/Python parse and `strings`. Do not modify
them.

---

## 4. GPU hardware and register-level facts

### 4.1 Adreno 330 / Oxili in MSM8974

From `arch/arm/boot/dts/msm8974-gpu.dtsi` and Qualcomm MSM8974 documentation:

```text
msm_gpu: qcom,kgsl-3d0@fdb00000 {
    reg = <0xfdb00000 0x10000    /* kgsl_3d0_reg_memory   */
           0xfdb20000 0x10000>;  /* kgsl_3d0_shader_memory */
    interrupts = <0 33 0>;
    qcom,id = <0>;
    qcom,chipid = <0x03030000>;  /* a3xx, A330 */
    qcom,initial-pwrlevel = <1>;
    qcom,idle-timeout = <80>;    /* ms */
    qcom,clk-map = <0x0000006>;  /* KGSL_CLK_CORE | KGSL_CLK_IFACE */
    iommu = <&kgsl_iommu>;
    vddcx-supply = <&gdsc_oxili_cx>;
    vdd-supply  = <&gdsc_oxili_gx>;
}
```

GPU power levels in `msm8974-gpu.dtsi` (MSM8974 base):

| Level | GPU clock | Bus case | IO fraction |
|---|---:|---:|---:|
| 0 | 450 MHz | 8 | 33% |
| 1 | 320 MHz | 5 | 66% |
| 2 | 200 MHz | 2 | 100% |
| 3 | 27 MHz | 0 | 0% |

The QNX `GSLKernel-A330.so` also contains a 8974 V3 / 578 MHz DCVS table and
source messages for `MSM8974AB` chip IDs. The actual clock is managed by
GSL/DCVS and the power manager; do not treat the DTS table as the only
possible clock.

Hardware block names seen in source and drivers:

- **Oxili / a3xx / A330** = Adreno 330 3D core
- **RBBM, CP, PFP, ME, SP, TP, RB, VFD, HLSQ, TSE, UCHE, VBIF** = GPU
  sub-blocks/registers (`drivers/gpu/msm/a3xx_reg.h`)
- **GPUMMU** / **SMMU** = GPU virtual-memory translation
- **OCMEM** = on-chip memory used by GPU/display/media (`/dev/ocmem`)
- **GDSC oxili_cx / oxili_gx** = GPU power rails
- **C2D** = separate 2D blitter engine (`c2d30-a3xx.so`), not the 3D core

Adreno 330 capabilities per Qualcomm: OpenGL ES 3.0, OpenCL 1.2-class compute,
FlexRender tile/direct rendering. On this BB10/QNX image the **exposed**
graphics APIs are EGL 1.4, OpenGL ES 1.1, OpenGL ES 2.0 and the C2D 2D path;
no OpenCL runtime library and no Vulkan library are installed.

### 4.2 QNX graphics stack layout

Config file: `/base/usr/lib/graphics/qc/graphics.conf` -> symlink to
`graphics_tigris.conf`. `libOSUser.so` requires the `GRAPHICS_ROOT` environment
variable; it reads `$GRAPHICS_ROOT/graphics.conf`.

Relevant config excerpt:

```ini
begin khronos
  begin egl display 1
    gpu-dlls   = libOSKernel.so GSLKernel.so
    egl-dlls   = libOSUser.so libpanel.so libGSLUser.so libadreno_utils.so egl14.so
    glesv2-dlls = libOSUser.so libpanel.so libGSLUser.so libadreno_utils.so OpenGLES20.so
    glesv1-dlls = libOSUser.so libpanel.so libGSLUser.so OpenGLES11.so
    eglsub-dlls = libscreen.so.1 libOSUser.so libGSLUser.so eglsub-screen.so
    c2d-dlls   = libOSUser.so libpanel.so libGSLUser.so c2d30.so
    gralloc-module = Adreno
  end egl display
  ...
end khronos
```

Files under `/base/usr/lib/graphics/qc/` (sizes from this unit):

| File | Size | Type / role |
|---|---:|---|
| `GSLKernel-A330.so` -> `asic_8974/GSLKernel-A330.so` | 327,344 B | QNX user-space KGSL/GSL kernel layer; loads GPU microcode; exports KGSL API |
| `asic_8974/GSLKernel-A330.so` | 327,344 B | 32-bit ARM ELF shared object; 90 defined dynsyms, 199 undefined |
| `asic_8974/pm4_microcode_a330_0_43.fw` | 9,220 B | PM4 command-processor microcode (version 0x43) |
| `asic_8974/pfp_microcode_nrt_a330_0_20.fw` | 2,212 B | PFP front-end microcode (version 0x20) |
| `libGSLUser.so` | 63,024 B | User-side GSL API (`gsl_*`): open device, contexts, command submission, shared memory |
| `libOSKernel.so` | 26,564 B | QNX OS abstraction layer for GSLKernel (`kos_*`) |
| `libOSUser.so` | 26,476 B | QNX OS abstraction layer for user graphics libraries |
| `libadreno_utils.so` | 9,600 B | Adreno command-buffer markers/utilities; loads `libGSLUser.so` |
| `egl14.so` | 96,856 B | Qualcomm EGL 1.4 driver (`qeglDrvAPI_*`) |
| `OpenGLES20.so` | 703,240 B | Qualcomm OpenGL ES 2.0 driver (`core_gl*`) |
| `OpenGLES11.so` | 166,212 B | Qualcomm OpenGL ES 1.1 driver |
| `a3xx/sc-a3xx.so` | 11,222,452 B | LLVM-based shader compiler, "Adreno300-SC"/Oxili (`TATICompiler`, `TATIVertexCompiler`, `TATIFragmentCompiler`, linker) |
| `a3xx/c2d30-a3xx.so` | 666,392 B | Adreno 2D engine (C2D) library |
| `a3xx/c2d30.so` | 96,240 B | C2D wrapper |
| `libpanel.so` | 26,024 B | Panel/display helper used by EGL/GLES |
| `QXProfiler.so` | 530,908 B | Qualcomm profiler support |
| `displayHAL-windermere.so` | 105,820 B | Display HAL for Windermere/Passport |
| `/base/usr/lib/libEGL.so` | 50,140 B | Public EGL entry library |
| `/base/usr/lib/libGLESv2.so` | 66,908 B | Public GLESv2 entry library |

Device nodes and Screen side:

```text
/dev/kgsl-3D            3D GPU resource manager node
/dev/kgsl-control       KGSL control node
/dev/c2d-control        2D C2D control node
/dev/blitter            blitter node
/dev/ocmem              on-chip memory
/dev/preservedmem       preserved memory
/dev/smmu               SMMU / IOMMU
/dev/screen             Screen window/display resource manager directory
/dev/screen/gpus/gpu-1  Screen GPU child
/dev/screen/input,mem,requests  Screen input/memory/request nodes
```

Running processes for context (PIDs vary per boot):

```text
/base/sbin/screen -U 311:311,25,113,435,312     window/display manager (many threads)
/base/bin/videoCore -U 406                      media/video service, not the 3D core
```

`GSLKernel-A330.so` is not a kernel `.so` in the Linux sense; it is a QNX
user-space component loaded through the graphics config that attaches QNX
resource managers and talks to the GPU hardware/PMEM/IOMMU/OCMEM/thermal
services. Its exported symbols include:

```text
kgsl_driver_init / exit / entry / destroy / suspend / resume
kgsl_device_start / stop / getproperty / setproperty
kgsl_device_regread / regwrite / regread_nolock / regwrite_nolock
kgsl_device_waitirq
kgsl_sharedmem_alloc / free / read / write / set / map / unmap / getmap
kgsl_cmdstream_issueibcmds / readtimestamp / waittimestampevent
kgsl_context_create / destroy
kgsl_perfcounter_select / deselect / read / query_selections
win_gpu_module_getfuncs
```

Imports and runtime dependencies include:

```text
libpmem_client.so          pmem memory allocation/mapping
libsmmu_client.so          system MMU / IOMMU
libocmem_client.so         OCMEM
libmmpm2_client_bf.so      MMPM power management
libthermal_client.so       thermal mitigation
kos_*                      QNX OS shim in libOSKernel.so
```

Debug/log strings in `GSLKernel-A330.so` reveal its source layout and build
metadata (useful for reverse-engineering orientation):

```text
../../../../../../../gsl/kernel/common/gsl_cmdstream.c
../../../../../../../gsl/kernel/common/gsl_cmdstream_3d.c
../../../../../../../gsl/kernel/common/gsl_context.c
../../../../../../../gsl/kernel/common/gsl_context_3d_oxili.c
../../../../../../../gsl/kernel/platform/ldd/qnx/gsl_cleanup.c
../../../../../../../gsl/kernel/platform/hal/qnx_common/gsl_dcvs.c
DATE=2015/03/10-12:19:56-EDT
HOST=br303cnc
STATE=prod
```

`GSLKernel-A330.so` is stripped of local symbols but keeps dynamic symbols and
verbose `os_alog`-style trace strings, so function names such as
`kgsl_cmdstream_3d_load_microcode`, `kgsl_cmdstream_3d_submit_init_cmds`,
`kgsl_hal_dcvs_init`, `kgsl_context_3d_dumptable` are directly discoverable in
the binary's string table. `nm -D` / `readelf --dyn-syms` gives addresses for
the 90 exported functions; `strings` plus cross-reference scanning locates
internal routines and firmware names.

### 4.3 GPU firmware loading

`GSLKernel-A330.so` contains the firmware loader path:

```text
kgsl_cmdstream_3d_bootstrap_load_microcode
open_microcode
kgsl_cmdstream_3d_load_microcode_jumptable
kgsl_cmdstream_3d_load_microcode
kgsl_cmdstream_3d_submit_init_cmds
```

Firmware name fragments in the binary:

```text
pm4_microcode_ + a330_0_43 + .fw   -> pm4_microcode_a330_0_43.fw
pfp_microcode_nrt_ + a330_0_20 + .fw -> pfp_microcode_nrt_a330_0_20.fw
```

Files on disk:

```text
/base/usr/lib/graphics/qc/asic_8974/pm4_microcode_a330_0_43.fw        9,220 B
/base/usr/lib/graphics/qc/asic_8974/pfp_microcode_nrt_a330_0_20.fw    2,212 B
```

Both are symlinked from the parent `graphics/qc/` directory. They are loaded
into the GPU's command processor/front-end at GPU start; they are not ARM
code and do not contain an ELF loader or CPU mode.

Header words observed (little-endian 32-bit words in the blobs):

- PFP blob at file offset `0x14`: `0x00330020` (chip `0x330`, version `0x20`)
- PM4 blob at file offset `0x04`: `0x00330043` (chip `0x330`, version `0x43`)

Both blobs are very small, low-entropy microcode images (a few kilobytes),
entirely consistent with GPU front-end/command-processor microcode. There is
no hidden multi-megabyte CPU firmware inside them.

### 4.4 Shader compiler (`sc-a3xx.so`)

`sc-a3xx.so` is an 11.2 MB ARM32 library implementing the Adreno 300-series
shader compiler. Notable embedded strings:

- `sc-a3xx.so`, `Adreno300-SC`, `a330`, `oxili`
- `TATICompiler`, `TATIVertexCompiler`, `TATIFragmentCompiler`, `TATILinker`
- `Internal compiler error`, `GLSL compile error`, `Link was successful`
- `SCOption_OXILI_*` options (bypass, scheduler, LLVM passes, UBOCACHE, etc.)
- LLVM debug/compiler strings: `DW_LANG_OpenCL`, `opencl.kernels`,
  `llvm.opencl.*`, `LLVMConverter`, `LLVMMIRConverter`
- `64-bit operator detected :` (a compiler diagnostic for 64-bit integer
  operators in shader/OpenCL input, which the compiler lowers to GPU
  instructions; it is not an AArch64 execution path)

This is a **compiler library**, not an OpenCL runtime. No `libOpenCL.so`,
`clBuildProgram`, `clCreateContext`, `clEnqueue*` API library was found under
`/base/usr/lib` or `/system/lib`. The `egl14.so` library only has Qualcomm
OpenCL event-observer extension hooks (`qeglDrvAPI_eglSync...OpenCLEvent...`)
for interop if a separate OpenCL stack were present.

### 4.5 GPU tuning / knobs found in the driver

Strings in `GSLKernel-A330.so` show:

- `/var/log/kgslconfig.txt` — optional DCVS/GPU clock override file. If present,
  the driver logs "overwriting default GPU setting!!!!" and parses tokens
  such as `GDCVS_FORCE_GPU_CLOCK_LEVEL`, `GDCVS_3D_CLOCK_LEVEL1/2/3`,
  `GDCVS_3D_BW_LEVEL1`, `GDCVS_GPU_BUSY_THRESHOLD*`,
  `GSL_GRP3D_DCVS_DISABLE`. **This is a real control surface**; only create it
  for controlled experiments, back up any existing file, and remove it
  afterwards.
- `/dev/power/mgr` — power manager endpoint for GPU DCVS votes.
- `uname_m` environment/chip-id handling: `MSM8974_ES2`, `MSM8974AB`,
  `MSM8974_ES1.1` style strings; the driver chooses chip/clock tables from
  chip ID or `uname_m`.
- Thermal mitigation via `libthermal_client.so`; GPU DCVS via `libmmpm2_client_bf.so`.

No user-facing `pidin` command or PPS file directly sets GPU clocks; the
supported user-facing graphics path is EGL/GLES/GSL, not register pokes.

---

## 5. GPU driver reverse-engineering notes

What static analysis of the copied files showed (kept local; not published):

| Artifact | Observation |
|---|---|
| `GSLKernel-A330.so` | ELF32 ARM DYN, entry `0x4068`, soft-float EABI flags; exports 90 KGSL functions; imports `kos_*`, `libpmem_client.so`, `libsmmu_client.so`, `libocmem_client.so`, `libmmpm2_client_bf.so`, `libthermal_client.so`; contains `/dev/kgsl-3D`, `/dev/kgsl-control`, `/dev/kgsl-2D0/2D1` resmgr attach strings; verbose source-file and function-name log strings |
| `libGSLUser.so` | ELF32 ARM DYN; 75 exports; user-side `gsl_*` API; imports QNX `MsgSendv`, OS/mutex/event helpers; `gsl_library_open`, `gsl_device_open`, `gsl_command_issueib`, `gsl_context_create`, `gsl_memory_*` |
| `libOSKernel.so` / `libOSUser.so` | ELF32 ARM DYN; QNX OS wrappers (`kos_*`, `os_*`) and library/config loader (`__khrOpenGraphicsConf`, `__khrEnumerateDisplays`, `__khrLoadLibraryString`) |
| `libadreno_utils.so` | ELF32 ARM DYN; command-buffer marker helpers; dynamic dependency on `libGSLUser.so` |
| `egl14.so` | ELF32 ARM DYN; Qualcomm EGL 1.4 driver (`qeglDrvAPI_*`), supports `EGL_OPENGL_ES_API`; OpenCL event-observer hooks only; `adreno_cached_blob.bin` cache string |
| `OpenGLES20.so` | ELF32 ARM DYN; 749 exports; Qualcomm GLES2 driver (`core_gl*`) |
| `sc-a3xx.so` | ELF32 ARM DYN; 11.2 MB LLVM/TATI shader compiler with GLSL ES + OpenCL-language compiler pieces; no runtime |
| Firmware blobs | 2,212 B PFP + 9,220 B PM4 microcode; header version/chip words match filenames; no strings/ELF/ARM code |

Practical static-analysis workflow for GPU files:

1. Read-only copy from `/base/usr/lib/graphics/qc/**` (and optionally
   `/base/usr/bin/screen` or `/base/bin/videoCore` if investigating the
   window manager) to a temporary shared directory.
2. `ntoarm-readelf.exe -h -S -l -s` for ELF format, dynamic symbols, imports.
3. `ntoarm-strings.exe -n 4` for source paths, function names, config paths,
   error messages.
4. `ntoarm-objdump.exe -d --start-address=... --stop-address=...` or Python
   `capstone` on exported functions/interesting addresses. Remember Thumb
   function addresses have the low bit set (e.g. `0x119c9` means Thumb at
   `0x119c8`).
5. `ntoarm-objdump -s -j .rodata` / Python to map strings to virtual addresses
   and find code references.

What was **not** done/claimed here: no complete decompilation of every GSL
function, no reverse-engineered OpenCL runtime, no GPU microcode disassembler,
no register-level performance measurement. Treat the above as solid map-level
facts.

---

## 6. Using and probing the GPU from QNX

### 6.1 Environment and libraries

For standalone probes run from a root shell or `/var/rootdata` binary:

```sh
export PATH=/proc/boot:/base/bin:/base/sbin:/base/usr/bin:/base/usr/sbin:/bin:/usr/bin:/sbin:/usr/sbin
export GRAPHICS_ROOT=/base/usr/lib/graphics/qc
export LD_LIBRARY_PATH=/base/usr/lib:/base/lib:/usr/lib:/lib:/base/usr/lib/graphics/qc
```

Link a QNX program against the public libraries:

```sh
qnx-gcc -std=gnu99 -O2 glinfo.c -o glinfo -lEGL -lGLESv2 -lscreen
```

Headers live in the QNX NDK sysroot:

```text
C:\bb\qnx-target\usr\include\EGL\egl.h
C:\bb\qnx-target\usr\include\GLES\egl.h
C:\bb\qnx-target\usr\include\GLES2\gl2.h
C:\bb\qnx-target\usr\include\GLES3\gl3.h
```

### 6.2 EGL/GLES probe (tested on device)

`tools/gpu/glinfo.c` creates an EGL pbuffer (16x16) and requests an
OpenGL ES 2.0 context, then prints vendor/renderer/version and extensions.
It does not create a visible window. Copy it to `/var/rootdata/glinfo` and
run as root with the environment above.

Actual output from this Passport (2026-12-18):

```text
EGL=1.4 vendor=Qualcomm, Inc version=1.4 apis=OpenGL_ES
GL_VENDOR=Qualcomm
GL_RENDERER=Adreno (TM) 330
GL_VERSION=OpenGL ES 2.0 3929146
GL_EXTENSIONS_LEN=1169
EXT_HAS EXT_color_buffer
EXT_HAS GL_OES_vertex_array_object
EXTS=GL_AMD_compressed_ATC_texture GL_AMD_performance_monitor
     GL_AMD_program_binary_Z400 GL_EXT_debug_label GL_EXT_debug_marker
     GL_EXT_discard_framebuffer GL_EXT_robustness GL_EXT_texture_format_BGRA8888
     ... GL_QCOM_tiled_rendering GL_QCOM_writeonly_rendering ...
```

Notes on the probe result:

- This proves the QNX EGL/GLES path reaches the real Adreno 330 through the
  GSL driver.
- The probe requested an ES 2.0 context, so `GL_VERSION` reports the ES 2.0
  profile; Adreno 330 hardware/GLES3 support is documented by Qualcomm. The
  returned extension list has no compute-shader or OpenCL extension.
- Without `GRAPHICS_ROOT` the probe failed at `eglGetDisplay` with
  `err=0x3001` (EGL_NOT_INITIALIZED) — the config file was not found, even
  though the libraries loaded. Set `GRAPHICS_ROOT` first.
- The probe ran as root through the root shell. A normal app process should
  use the same QNX graphics stack (native apps already do); root is only needed
  for `/var/rootdata` staging and root-only diagnostics.

### 6.3 Other GPU/graphics access routes

- **`/dev/kgsl-3D`, `/dev/kgsl-control`** — QNX resource-manager device nodes
  owned by the GSLKernel component; user API is via `libGSLUser.so` (GSL
  functions), not raw ioctls in public headers. Do not poke these nodes from
  random scripts.
- **C2D 2D path** — config `c2d-dlls` uses `c2d30.so`/`c2d30-a3xx.so` via
  `libGSLUser.so`/`libadreno_utils`; `/dev/c2d-control` and `/dev/blitter` are
  root-only raw nodes.
- **Screen compositor** — `/base/sbin/screen` manages windows/display through
  `/dev/screen`; `/dev/screen/gpus/gpu-1` is its GPU child.
- **No OpenCL** — there is no `libOpenCL.so` or `cl*` implementation on the
  device, so `clGetPlatformIDs`/`clEnqueue*` programs cannot be built or run
  today. `sc-a3xx.so`'s OpenCL-language compiler pieces are internal to the
  shader compiler, not an exposed runtime.
- **No Vulkan** — no `libvulkan.so` / Vulkan ICD found.
- **No user-facing GPU temperature/clock PPS file found.** Thermal/power
  observation is indirect via `/pps/services/power/*`, `/pps/services/backlight/*`
  and `slog2` logs; GPU DCVS logs are in `GSLKernel-A330.so`/slog.

---

## 7. Hardware relationships and common confusions

1. **Adreno 330 was a 32-bit-era GPU.** In Qualcomm's shipping lineup it was
   paired with the 32-bit Snapdragon 800/801/801AC (Krait 400). The 64-bit
   Snapdragon 410/615/808/810 used Adreno 306/405/418/430; the 32-bit
   Snapdragon 805 used Adreno 420. Some web headlines mislabeled Snapdragon
   801 as 64-bit, and Snapdragon 800/801 has a 64-bit aggregate memory bus
   (2x 32-bit LPDDR3 channels) — neither makes Krait 400 or Adreno 330 a
   64-bit AArch64 CPU.
2. **The GPU is not a CPU.** Adreno 330 executes PM4 command streams and
   shader programs under control of the GSL/KGSL driver. It has no ARM
   instruction decoder, no Linux/ELF process loader, no syscall handler and no
   AArch64 exception levels. It cannot run ARM64 Linux applications.
3. **Tiny microcode != CPU firmware.** The 2.2 KB PFP and 9.2 KB PM4 blobs
   are command-processor microcode. They do not contain hidden general-purpose
   CPU code or CPU instruction-set emulation.
4. **`sc-a3xx.so` "64-bit operator detected"** is an LLVM/shader-compiler
   diagnostic about 64-bit integer operators in shader/OpenCL language input;
   those are lowered to GPU instructions. It is not an AArch64 execution
   mode or a 64-bit CPU capability.
5. **`/dev/kgsl-*` and `/dev/screen` are QNX services**, not Linux kernel
   interfaces. Linux-side KGSL source in the MSM8974 kernel tree is a useful
   reference for register/command semantics, but the names and ABI differ; on
   BB10 the QNX libraries are `GSLKernel-A330.so` / `libGSLUser.so` /
   `egl14.so` / `OpenGLES20.so`.
6. **VideoCore process is media, not the 3D GPU.** `/base/bin/videoCore` is a
   multimedia service; the 3D core is accessed via GSL/EGL/GLES.

---

## 8. Command cheat sheet

All read-only unless marked. Use the root script pipe for commands marked
`r`; use normal user shell for read-only public files.

| Task | Command |
|---|---|
| CPU identity | `uname -a`; `cat /proc/cpuinfo` |
| Process/thread view | `pidin`; `pidin \| /base/usr/bin/grep -E 'screen\|videoCore\|kgsl'` |
| Power/backlight state | `cat /pps/services/power/control`; `cat /pps/services/backlight/display0/state` |
| eMMC partitions | `ls -la /dev/emmc` |
| GPU device nodes | `ls -l /dev/kgsl-3D /dev/kgsl-control /dev/ocmem /dev/smmu /dev/c2d-control /dev/blitter /dev/screen/gpus/gpu-1` |
| Graphics stack files | `ls -l /base/usr/lib/graphics/qc /base/usr/lib/graphics/qc/asic_8974 /base/usr/lib/graphics/qc/a3xx` |
| Graphics config | `cat /base/usr/lib/graphics/qc/graphics.conf`; `cat /base/usr/lib/graphics/qc/graphics_tigris.conf` |
| GPU microcode files | `ls -l /base/usr/lib/graphics/qc/asic_8974/*.fw`; hex dump with host Python (see section 4.3) |
| GPU driver symbols (host copy) | `C:\bb\qnx-host\usr\bin\ntoarm-nm.exe -D GSLKernel-A330.so` |
| GPU driver strings (host copy) | `C:\bb\qnx-host\usr\bin\ntoarm-strings.exe -n 6 GSLKernel-A330.so \| Select-String -Pattern 'kgsl\|microcode\|a330\|Oxili\|kgslconfig'` |
| Run EGL/GLES probe | copy `tools/gpu/glinfo.c`-built binary to `/var/rootdata/glinfo`; `GRAPHICS_ROOT=/base/usr/lib/graphics/qc LD_LIBRARY_PATH=/base/usr/lib:/base/lib:/usr/lib:/lib /var/rootdata/glinfo` |
| Read-only bootloader analysis | host `ntoarm-readelf -h` / `ntoarm-strings` on `recon/bootloaders-imggen/imggen/*` |
| Avoid | Writing `/dev/emmc/*`, creating `/var/log/kgslconfig.txt` casually, `cat`ting `/dev/mem`, modifying `/dev/kgsl-*`, publishing vendor libs/firmware |

---

## 9. Known gotchas and limitations

1. **`GRAPHICS_ROOT` is mandatory for standalone EGL.** Without it,
   `eglGetDisplay` fails (`0x3001`). Set it to `/base/usr/lib/graphics/qc`.
2. **QNX shell missing tools:** `head`, `tr`, `curl`, `wget`, `python*`,
   `openssl`, `nc`, `telnet` are not in the base PATH. Use `tail`, `grep`
   (`/base/usr/bin/grep`), `sed` (`/bin/sed`), `awk`, `find`
   (`/base/usr/bin/find`), `cat`.
3. **`/proc/version` is not QNX `uname`:** it reports a Linux-style
   `3.2.41-QNX (android-player@blackberry.com)` compatibility string on this
   unit. Use `uname -a`, `uname -m` and `/base/etc/os.version` for OS/arch.
4. **`/dev/swinfo` is root-only and zero-length-looking** — it is a QNX device
   node; `cat` may give nothing without the right devctl. Do not write it.
5. **Bootloader files are signed/fused:** raw MBN files do not have ELF
   headers; `readelf` rejects them. PBL is internal mask ROM and is not in any
   dump. SBL/TZ/RPM/APPSBL are 32-bit ARM code.
6. **No OpenCL runtime, no Vulkan:** the compiler library contains OpenCL
   language strings but there is no `libOpenCL.so`; `egl14.so` only has
   interop hooks.
7. **GLES probe requested ES2:** its `GL_VERSION` string is ES 2.0; ES3 API
   availability on Adreno 330 is a hardware/driver capability, not something
   to infer from the ES2 context string. The extension list is the actual ES2
   context's extensions.
8. **Do not confuse `libGSLUser.so` with a public stable ABI:** it has debug
   symbols/strings but is a Qualcomm/BlackBerry graphics driver component.
   Direct use from apps is outside normal public EGL/GLES APIs and may break
   across builds.
9. **GPU DCVS override file** `/var/log/kgslconfig.txt` is read by
   `GSLKernel-A330.so` if present. It can change GPU clocks/bus/DCVS; leave it
   absent for normal use.
10. **Root is not persistent by uid alone:** use `/base/bin/__root` for
    root-only commands; `$UID`/`id` are unreliable in QNX ksh.

---

## 10. Live verification snapshot (2026-12-18)

Confirmed on the current phone:

- `uname -a`: QNX 8.0, `MSM8974AA_ES1.1_PVS14SB1_WINDERMEREEMEA_Rev:05 armle`.
- `/proc/cpuinfo`: 4 processors, ARMv7 rev 4 (v7l), implementer `0x51`,
  part `0x00f` (Krait), features `swp half thumb fastmult vfp edsp thumbee
  neon vfpv3`.
- QNX graphics files/libraries listed in section 4.2 exist with the shown
  sizes; `/base/usr/lib/graphics/qc/graphics.conf` points to
  `graphics_tigris.conf`; `/dev/kgsl-3D`, `/dev/kgsl-control`, `/dev/ocmem`,
  `/dev/smmu`, `/dev/c2d-control`, `/dev/blitter` exist.
- EGL/GLES probe result: `EGL 1.4 Qualcomm`, `GL_VENDOR=Qualcomm`,
  `GL_RENDERER=Adreno (TM) 330`, `GL_VERSION=OpenGL ES 2.0 3929146`,
  1,169-byte extension string; probe run as root with `GRAPHICS_ROOT` set.
- No `libOpenCL.so` / OpenCL/Vulkan runtime library found in QNX
  `/base/usr/lib`, `/base/lib`, `/usr/lib` or Android `/system/lib`.
- Bootloader files in `recon/bootloaders-imggen/imggen/` are 32-bit ARM
  (ELF32 `EM_ARM` where ELF) or raw QCOM MBN; Passport boot0/boot1 dumps in
  `recon/dumps-passport/` are 4 MiB each; `boot0.img` starts with EFI GPT.
- Static analysis of copied GPU libraries/firmware: `GSLKernel-A330.so` exports
  90 KGSL functions and references PFP/PM4 microcode; `libGSLUser.so` exports
  75 GSL functions; `sc-a3xx.so` is an LLVM/TATI shader compiler; PFP/PM4 blobs
  are 2,212 B / 9,220 B with version words `0x20` / `0x43`.

Not exercised / not verified in this pass:

- Writing any boot partition, NVRAM, RPMB or `/dev/kgsl-*` node (intentionally
  not done).
- Running GPU compute kernels or an OpenCL program (no runtime library).
- Full decompilation of every GSLKernel function or shader compiler internals.
- GPU clock/DCVS override via `/var/log/kgslconfig.txt` (documented from
  driver strings only; treat as controlled experiment if ever tested).

---

## 11. Related files and references

- `tools/gpu/glinfo.c` — EGL/GLES probe source used for the live test.
- `notes/wireless-radio-map-2026-12-17.md` — radio hardware map in the same
  style.
- `notes/HANDOFF-2026-12-13.md` — current access/build/device handoff state.
- `recon/bootloaders-imggen/imggen/` — extracted Passport/MSM8974 bootloader
  components.
- `recon/dumps-passport/` — `bb0_full.bin`, `bb1_full.bin`, `os0_8M.bin`,
  heads.
- `recon/passport-android-dump/emmc-full-backup/` — larger eMMC backups
  (system, boot, bootarea, etc.).
- `C:\bb\src\android_kernel_blackberry_msm8974-lineage-18.1` — MSM8974 Linux
  kernel reference source: `arch/arm/mach-msm/clock-krait-8974.c`,
  `krait-regulator.c`, `msm-krait-l2-accessors.c`,
  `arch/arm/boot/dts/msm8974-gpu.dtsi`, `drivers/gpu/msm/adreno_a3xx.c`,
  `a3xx_reg.h`, `kgsl*.c`.
- External hardware references: Qualcomm Snapdragon 801 product brief
  (32-bit Krait 400, Adreno 330); Snapdragon 808/810 product briefs (64-bit
  CPUs with Adreno 418/430, illustrating that Adreno 330 belongs to the
  32-bit generation); QNX Screen/EGL graphics configuration layout.
