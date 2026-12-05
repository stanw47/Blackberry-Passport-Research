# Build a11shell (A11 card host: screen window + 4471 frame client + PPS launch).
# Usage: .\build_a11shell.ps1
$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$w = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build'

& "$bin\arm-none-eabi-gcc.exe" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall `
    -D__ARM__ -D__LITTLEENDIAN__ -D__QNXNTO__ `
    -I "$bbt\usr\include" -I $q -I $a "$a\a11shell.c" `
    -o "$a\out\a11shell.o" 2>&1 | Out-File "$a\out\build_a11shell.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11shell.log" | Select-String 'error:' -Context 0,1 |
        Select-Object -First 8 | ForEach-Object { $_.Line; $_.Context.PostContext }
    throw "a11shell compile failed"
}

& "$bin\arm-none-eabi-ld.exe" -pie -z now --allow-shlib-undefined `
    --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start -o "$a\out\a11shell" `
    "$a\out\start_min.o" "$a\out\note.o" "$a\out\a11shell.o" `
    -L "$bbt\armle-v7\usr\lib" -L "$bbt\armle-v7\lib" `
    -l:libscreen.so.1 -l:libsocket.so.3 `
    -L $w -l:libc.so -L "$a\stub" -l:libc.so.3 2>&1 |
    Out-File "$a\out\build_a11shell_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11shell_link.log" | Select-Object -Last 10
    throw "a11shell link failed"
}

Get-Item "$a\out\a11shell" | ForEach-Object {
    "built $($_.FullName) $($_.Length) bytes"
}
