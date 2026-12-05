# Build a11core (replacement for the 4.3 player /system/bin/init).
# Usage: .\build_a11core.ps1
$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$w = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Classic-Research\ws1\build'
$gcc = (Get-ChildItem "$bin\..\lib\gcc\arm-none-eabi" -Directory -ErrorAction SilentlyContinue |
    Select-Object -First 1).FullName

& "$bin\arm-none-eabi-gcc.exe" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall `
    -D__ARM__ -D__LITTLEENDIAN__ -D__QNXNTO__ `
    -I "$bbt\usr\include" -I $q -I $a "$a\a11core.c" `
    -o "$a\out\a11core.o" 2>&1 | Out-File "$a\out\build_a11core.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11core.log" | Select-String 'error:' -Context 0,1 |
        Select-Object -First 8 | ForEach-Object { $_.Line; $_.Context.PostContext }
    throw "a11core compile failed"
}

# Static like the stock init: the player app namespace has no libc.so.3 /
# libsocket.so.3 on its default search path, so a dynamic a11core cannot be
# exec'd by android_launcher.
& "$bin\arm-none-eabi-ld.exe" -static -e _start -o "$a\out\a11core" `
    "$a\out\start_min.o" "$a\out\note.o" "$a\out\a11core.o" `
    --start-group -L "$bbt\armle-v7\lib" -L "$bbt\armle-v7\usr\lib" `
    -l:libc.a -l:libsocket.a --end-group -L $gcc -lgcc 2>&1 |
    Out-File "$a\out\build_a11core_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11core_link.log" | Select-Object -Last 10
    throw "a11core link failed"
}

Get-Item "$a\out\a11core" | ForEach-Object {
    "built $($_.FullName) $($_.Length) bytes"
}
