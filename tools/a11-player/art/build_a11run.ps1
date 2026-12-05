# Build a11run (setgid/setuid + exec helper for the A11 runtime).
# Usage: .\build_a11run.ps1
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
    -I "$bbt\usr\include" -I $q -I $a "$a\a11run.c" `
    -o "$a\out\a11run.o" 2>&1 | Out-File "$a\out\build_a11run.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11run.log" | Select-String 'error:' -Context 0,1 |
        Select-Object -First 8 | ForEach-Object { $_.Line; $_.Context.PostContext }
    throw "a11run compile failed"
}

# Static: the relay/player namespace has no libc.so.3 on its default path.
& "$bin\arm-none-eabi-ld.exe" -static -e _start -o "$a\out\a11run" `
    "$a\out\start_min.o" "$a\out\note.o" "$a\out\a11run.o" `
    --start-group -L "$bbt\armle-v7\lib" -L "$bbt\armle-v7\usr\lib" `
    -l:libc.a -l:libsocket.a --end-group -L $gcc -lgcc 2>&1 |
    Out-File "$a\out\build_a11run_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_a11run_link.log" | Select-Object -Last 10
    throw "a11run link failed"
}

Get-Item "$a\out\a11run" | ForEach-Object {
    "built $($_.FullName) $($_.Length) bytes"
}
