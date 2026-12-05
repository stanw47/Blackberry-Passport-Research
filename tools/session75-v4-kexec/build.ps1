# Build the session-75 BB10/ARMv7 tools with the BB NDK (10.3.1).
# The NDK and repo paths contain spaces; qcc/cc1 mishandles them, so use the
# Windows 8.3 short paths.
# Usage: powershell -ExecutionPolicy Bypass -File build.ps1
$ErrorActionPreference = 'Stop'

$ndk    = 'C:\Users\STANLE~1\Desktop\APPSFO~1\SDK~1\bbndk'
$qnxhost = Join-Path $ndk 'host_10_3_1_12\win32\x86'
$target = Join-Path $ndk 'target_10_3_1_995\qnx6'

$env:QNX_HOST   = $qnxhost
$env:QNX_TARGET = $target
$env:PATH       = "$qnxhost\usr\bin;$env:PATH"

$qcc  = Join-Path $qnxhost 'usr\bin\qcc.exe'
$here = 'C:\Users\STANLE~1\Desktop\BL435D~1\tools\SE09F1~1'

$cflags = @(
    '-V', '4.8.3,gcc_ntoarmv7le',
    '-Wc,-std=gnu99', '-O2', '-marm', '-Wall',
    '-mfloat-abi=softfp',   # BB10 userland is soft-float ABI (EF_ARM_ABI_FLOAT_SOFT)
    '-D_FILE_OFFSET_BITS=64', '-D_LARGEFILE64_SOURCE'
)

& $qcc @cflags -o (Join-Path $here 'asrw') (Join-Path $here 'asrw.c')
if ($LASTEXITCODE -ne 0) { throw "asrw build failed" }

& $qcc @cflags -o (Join-Path $here 'phase1') (Join-Path $here 'phase1.c')
if ($LASTEXITCODE -ne 0) { throw "phase1 build failed" }

Get-ChildItem $here -File | Where-Object { $_.Name -in @('asrw', 'phase1') } |
    Select-Object Name, Length
