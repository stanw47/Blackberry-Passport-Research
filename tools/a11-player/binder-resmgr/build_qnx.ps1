# build_qnx.ps1 — build the A11 binder resmgr as a BB10/QNX ARM PIE.
#
# Requires:
#   - Arm GNU Toolchain (arm-none-eabi) on PATH or ARM_BIN set
#   - QNX 6.6 target headers, QNX_INC set (from tools/qnx-sdk)
#
# Produces:
#   binder          PIE, dynamic linker /usr/lib/ldqnx.so.2
#   stub/libc.so.3  link-time stub (runtime resolves against device libc)
$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$arm = $env:ARM_BIN
if (-not $arm) {
    $arm = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
}
$qnx = $env:QNX_INC
if (-not $qnx) {
    $qnx = Join-Path $here '..\..\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
}
$gcc = Join-Path $arm 'arm-none-eabi-gcc.exe'
$as  = Join-Path $arm 'arm-none-eabi-as.exe'
$ld  = Join-Path $arm 'arm-none-eabi-ld.exe'

$defs = @('-D__ARM__', '-D__LITTLEENDIAN__', '-D__QNXNTO__')
$cflags = @('-c', '-marm', '-mcpu=cortex-a7', '-O2', '-std=gnu99',
            '-ffreestanding', '-fno-builtin', '-fPIC', '-Wall', '-Wextra') + $defs

Push-Location $here
try {
    & $gcc @cflags -I $qnx -I . binder_core.c -o binder_core.o
    if ($LASTEXITCODE) { throw 'binder_core.c failed' }

    & $gcc @cflags -I $qnx -I . resmgr_qnx.c -o resmgr_qnx.o
    if ($LASTEXITCODE) { throw 'resmgr_qnx.c failed' }

    & $as -o stub.o stub.s
    if ($LASTEXITCODE) { throw 'stub.s failed' }
    New-Item -ItemType Directory -Force stub | Out-Null
    & $ld -shared -soname libc.so.3 -o stub/libc.so.3 stub.o
    if ($LASTEXITCODE) { throw 'stub link failed' }

    & $as -o start_min.o start_min.S
    if ($LASTEXITCODE) { throw 'start_min.S failed' }

    & $ld -pie -z now --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start `
        -L ./stub -o binder start_min.o binder_core.o resmgr_qnx.o -l:libc.so.3
    if ($LASTEXITCODE) { throw 'link failed' }

    Write-Host 'built:' (Join-Path $here 'binder')
    & (Join-Path $arm 'arm-none-eabi-size.exe') binder
    & (Join-Path $arm 'arm-none-eabi-readelf.exe') -l binder | Select-String 'interpreter|LOAD|Entry'
}
finally {
    Pop-Location
}
