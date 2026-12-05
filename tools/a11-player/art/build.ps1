# Build (and optionally deploy) the A11 probe + compat shim.
# Usage: .\build.ps1 [-Deploy]
param([switch]$Deploy)

$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$b = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\binder-resmgr'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$w = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build'
$defs = @('-D__ARM__', '-D__LITTLEENDIAN__', '-D__QNXNTO__')

Remove-Item "$a\out\a11compat.o", "$a\out\a11artprobe.o" -ErrorAction SilentlyContinue

& "$bin\arm-none-eabi-gcc.exe" -c -marm -mcpu=cortex-a7 -O2 -std=gnu99 -ffreestanding `
    -fno-builtin -fPIC -Wall @defs -I $q -I $a -I $b "$a\a11compat.c" -o "$a\out\a11compat.o" 2>&1 |
    Out-File "$a\out\build_compat.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_compat.log" | Select-String 'error:' -Context 0,1 | Select-Object -First 6 | ForEach-Object { $_.Line; $_.Context.PostContext }
    exit 1
}
& "$bin\arm-none-eabi-ld.exe" -shared -z now -soname liba11compat.so -o "$a\out\liba11compat.so" `
    "$a\out\note.o" "$a\out\a11compat.o" -L "$a\stub" -l:libc.so.3 2>&1 |
    Out-File "$a\out\build_compat_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_compat_link.log" | Select-Object -Last 5
    exit 1
}

& "$bin\arm-none-eabi-gcc.exe" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu99 -ffreestanding `
    -fno-builtin -fPIC -Wall @defs -I $q -I "$bbt\usr\include" -I $a "$a\a11artprobe.c" -o "$a\out\a11artprobe.o" 2>&1 |
    Out-File "$a\out\build_probe.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_probe.log" | Select-String 'error:' -Context 0,1 | Select-Object -First 6 | ForEach-Object { $_.Line; $_.Context.PostContext }
    exit 1
}
& "$bin\arm-none-eabi-ld.exe" -pie -z now -z stack-size=0x800000 --allow-shlib-undefined --export-dynamic `
    --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start -o "$a\out\a11artprobe" `
    "$a\out\start_min.o" "$a\out\note.o" "$a\out\a11artprobe.o" `
    -L "$bbt\armle-v7\usr\lib" -l:libscreen.so.1 `
    -L "$a\stub" -L "$a\out" -L $w -l:libc.so.3 -l:libc.so -l:liba11compat.so 2>&1 |
    Out-File "$a\out\build_probe_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_probe_link.log" | Select-Object -Last 5
    exit 1
}

"build ok: liba11compat.so + a11artprobe"

if ($Deploy) {
    $py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
    $env:BB_KEY = 'C:\Users\Stanley Williamson\AppData\Local\Temp\opencode\bb\bb_key15'
    $env:BB_TIMEOUT = '60'
    & $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; sleep 1; echo killed' 2>&1 | Select-Object -Last 1
    & $py "$a\bb.py" put "$a\out\liba11compat.so" /accounts/devuser/a11art/shim/liba11compat.so 2>&1 | Select-Object -Last 1
    & $py "$a\bb.py" put "$a\out\a11artprobe" /accounts/devuser/a11art/a11artprobe 2>&1 | Select-Object -Last 1
    "deployed"
}
