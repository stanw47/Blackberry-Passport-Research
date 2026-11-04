# Build a11dispd (visible QNX screen window + frame server + touch input).
# Usage: .\build_dispid.ps1 [-Deploy]
param([switch]$Deploy)

$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$w = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'

& "$bin\arm-none-eabi-gcc.exe" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall `
    -D__ARM__ -D__LITTLEENDIAN__ -D__QNXNTO__ `
    -I $q -I "$bbt\usr\include" -I $a "$a\a11dispd.c" `
    -o "$a\out\a11dispd.o" 2>&1 | Out-File "$a\out\build_dispid.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_dispid.log" | Select-String 'error:' -Context 0,1 |
        Select-Object -First 8 | ForEach-Object { $_.Line; $_.Context.PostContext }
    throw "a11dispd compile failed"
}

& "$bin\arm-none-eabi-ld.exe" -pie -z now --allow-shlib-undefined `
    --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start -o "$a\out\a11dispd" `
    "$a\out\start_min.o" "$a\out\note.o" "$a\out\a11dispd.o" `
    -L "$bbt\armle-v7\usr\lib" -L "$bbt\armle-v7\lib" `
    -l:libscreen.so.1 -l:libsocket.so.3 `
    -L $w -l:libc.so -L "$a\stub" -l:libc.so.3 2>&1 |
    Out-File "$a\out\build_dispid_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_dispid_link.log" | Select-Object -Last 10
    throw "a11dispd link failed"
}

Get-Item "$a\out\a11dispd" | ForEach-Object {
    "built $($_.FullName) $($_.Length) bytes"
}
& "$bin\arm-none-eabi-strings.exe" "$a\out\a11dispd" 2>&1 |
    Select-String -Pattern 'input: event thread|set sensitivity|input: type' |
    ForEach-Object { $_.Line }

if ($Deploy) {
    if (!$env:BB_KEY) {
        $cand = Get-ChildItem "$env:TEMP\opencode\bb\bb_key*" -File -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -notmatch '\.pub$' } |
            Sort-Object LastWriteTime -Descending | Select-Object -First 1
        if ($cand) { $env:BB_KEY = $cand.FullName }
    }
    if (!$env:BB_KEY) { throw "No SSH key: set BB_KEY" }
    $env:BB_HOST = '169.254.0.1'
    $env:BB_TIMEOUT = '60'
    & $py "$a\bb.py" put "$a\out\a11dispd" /accounts/devuser/a11art/a11dispd
    & $py "$a\bb.py" run 'chmod 755 /accounts/devuser/a11art/a11dispd; ls -l /accounts/devuser/a11art/a11dispd'
}
