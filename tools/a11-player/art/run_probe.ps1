# run_probe.ps1 - build compat + probe, deploy, run `creates`, fetch output.
# Usage: powershell -File run_probe.ps1 [-Tag name] [-Mode creates|create|getdef]
param(
    [string]$Tag = "run",
    [string]$Mode = "creates"
)
$ErrorActionPreference = 'Continue'
$a = Split-Path -Parent $MyInvocation.MyCommand.Path
$q = Join-Path $a '..\..\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$w = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$defs = @('-D__ARM__', '-D__LITTLEENDIAN__', '-D__QNXNTO__')

& "$bin\arm-none-eabi-gcc.exe" -c -marm -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall @defs -I $q -I $a `
    "$a\a11compat.c" -o "$a\out\a11compat.o" 2>&1 |
    Out-File "$a\out\build_compat.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_compat.log" | Select-String 'error:' | Select-Object -First 10
    throw "compat compile failed"
}
& "$bin\arm-none-eabi-ld.exe" -shared -z now -soname liba11compat.so `
    -o "$a\out\liba11compat.so" "$a\out\note.o" "$a\out\a11compat.o" `
    -L "$a\stub" -l:libc.so.3 2>&1 | Out-File "$a\out\build_compat_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) { throw "compat link failed" }

& "$bin\arm-none-eabi-gcc.exe" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall @defs -I $q -I $a `
    "$a\a11artprobe.c" -o "$a\out\a11artprobe.o" 2>&1 |
    Out-File "$a\out\build_probe.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_probe.log" | Select-String 'error:' | Select-Object -First 10
    throw "probe compile failed"
}
& "$bin\arm-none-eabi-ld.exe" -pie -z now --allow-shlib-undefined `
    --export-dynamic --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start `
    -o "$a\out\a11artprobe" "$a\out\start_min.o" "$a\out\note.o" `
    "$a\out\a11artprobe.o" -L "$a\stub" -L "$a\out" -L $w `
    -l:libc.so.3 -l:libc.so -l:liba11compat.so 2>&1 |
    Out-File "$a\out\build_probe_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) { throw "probe link failed" }

$env:BB_TIMEOUT = '25'
& $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; slay -f -s 9 a11artclean 2>/dev/null; sleep 1; echo cleaned' 2>&1 | Out-Null
& $py "$a\bb.py" put "$a\out\liba11compat.so" /accounts/devuser/a11art/shim/liba11compat.so 2>&1 | Out-Null
& $py "$a\bb.py" put "$a\out\a11artprobe" /accounts/devuser/a11art/a11artprobe 2>&1 | Out-Null

$bc = '/accounts/devuser/a11art/jars/core-oj.jar:/accounts/devuser/a11art/jars/core-libart.jar:' +
      '/accounts/devuser/a11art/jars/core-icu4j.jar:/accounts/devuser/a11art/jars/okhttp.jar:' +
      '/accounts/devuser/a11art/jars/bouncycastle.jar:/accounts/devuser/a11art/jars/apache-xml.jar:' +
      '/accounts/devuser/a11art/jars/framework.jar:/accounts/devuser/a11art/jars/ext.jar:' +
      '/accounts/devuser/a11art/jars/telephony-common.jar:/accounts/devuser/a11art/jars/voip-common.jar:' +
      '/accounts/devuser/a11art/jars/ims-common.jar:' +
      '/accounts/devuser/a11art/jars/framework-atb-backward-compatibility.jar'
$env:BB_TIMEOUT = '45'
$cmd = "cd /accounts/devuser/a11art; export LD_LIBRARY_PATH=/accounts/devuser/a11art/shim:/accounts/devuser/a11art/libs; " +
       "export ANDROID_ROOT=/accounts/devuser/a11art/root; export A11_BOOTCLASSPATH=$bc; ulimit -c 0; " +
       "./a11artprobe $Mode > $Tag.txt 2>&1; echo done"
& $py "$a\bb.py" run $cmd 2>&1 | Select-Object -Last 2

& $py "$a\bb.py" get "/accounts/devuser/a11art/$Tag.txt" "$a\out\$Tag.txt" 2>&1 | Out-Null
if (Test-Path "$a\out\$Tag.txt") {
    Write-Host "=== $Tag marks ==="
    Get-Content "$a\out\$Tag.txt" |
        Select-String -Pattern 'TLSPATCH|TLS:|SAFE|ART-FATAL|WS1MISS|calling|PMEM|SIGACT' |
        ForEach-Object { $_.Line }
    Write-Host "=== $Tag tail ==="
    Get-Content "$a\out\$Tag.txt" | Select-Object -Last 6
}
