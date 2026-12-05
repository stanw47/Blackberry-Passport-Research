# Build session-75 tools with the *proven* BB10 recipe (session29):
#   arm-none-eabi + stub libc.so.3 + minimal _start + -pie -z now
# The BB NDK qcc path produced hard-float-ABI binaries that BB10 refuses to exec.
$ErrorActionPreference = 'Stop'

$bin  = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$as   = Join-Path $bin 'arm-none-eabi-as.exe'
$ld   = Join-Path $bin 'arm-none-eabi-ld.exe'
$gcc  = Join-Path $bin 'arm-none-eabi-gcc.exe'
$here = 'C:\Users\STANLE~1\Desktop\BL435D~1\tools\SE09F1~1'   # 8.3 path (no spaces)

New-Item -ItemType Directory -Force -Path (Join-Path $here 'stub') | Out-Null

& $as -o (Join-Path $here 'stub.o') (Join-Path $here 'stub_min.s')
if ($LASTEXITCODE) { throw 'stub assemble failed' }
& $ld -shared -soname libc.so.3 -o (Join-Path $here 'stub\libc.so.3') (Join-Path $here 'stub.o')
if ($LASTEXITCODE) { throw 'stub link failed' }
& $as -o (Join-Path $here 'start_min.o') (Join-Path $here 'start_min.S')
if ($LASTEXITCODE) { throw 'start assemble failed' }

$cflags = @('-marm', '-O2', '-std=gnu99', '-fPIC', '-ffreestanding', '-fno-builtin',
            '-march=armv7-a', '-mfloat-abi=soft')

foreach ($t in @(@('asrw_min.c', 'asrw'), @('phase1_min.c', 'phase1'), @('phys1_min.c', 'phys1'), @('phase3_min.c', 'phase3'), @('handoff_min.c', 'handoff'), @('loop_min.c', 'loop'), @('handoff2_min.c', 'handoff2'), @('handoff3_min.c', 'handoff3'), @('ramlog_min.c', 'ramlog'))) {
    $src = Join-Path $here $t[0]
    $obj = Join-Path $here ($t[1] + '.o')
    $out = Join-Path $here $t[1]
    & $gcc @cflags -c $src -o $obj
    if ($LASTEXITCODE) { throw "$($t[1]) compile failed" }
    & $ld -pie -z now --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start `
        -L (Join-Path $here 'stub') -o $out (Join-Path $here 'start_min.o') $obj -l:libc.so.3
    if ($LASTEXITCODE) { throw "$($t[1]) link failed" }
}

$readelf = Join-Path $bin 'arm-none-eabi-readelf.exe'
foreach ($n in @('asrw', 'phase1', 'phys1', 'phase3', 'handoff', 'loop', 'handoff2', 'handoff3', 'ramlog')) {
    $p = Join-Path $here $n
    Write-Host "=== $n ==="
    & $readelf -h $p | Select-String 'Flags'
    & $readelf -l $p | Select-String 'interpreter'
    Get-Item $p | Select-Object Name, Length
}






