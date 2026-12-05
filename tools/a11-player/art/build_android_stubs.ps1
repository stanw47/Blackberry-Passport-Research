$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$defs = @('-D__ARM__', '-D__LITTLEENDIAN__', '-D__QNXNTO__')
& "$bin\arm-none-eabi-gcc.exe" -c -marm -mcpu=cortex-a7 -O2 -std=gnu99 `
    -ffreestanding -fno-builtin -fPIC -Wall @defs -I $q -I "$bbt\usr\include" `
    "$a\android_stubs.c" -o "$a\out\android_stubs.o" 2>&1 |
    Out-File "$a\out\build_stubs.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_stubs.log" | Select-Object -Last 20
    exit 1
}
& "$bin\arm-none-eabi-ld.exe" -shared -z now -soname libandroid.so `
    -o "$a\out\libandroid_stub.so" "$a\out\android_stubs.o" `
    -L "$a\stub" -l:libc.so.3 2>&1 |
    Out-File "$a\out\build_stubs_link.log" -Encoding utf8
if ($LASTEXITCODE -ne 0) {
    Get-Content "$a\out\build_stubs_link.log" | Select-Object -Last 20
    exit 1
}
Get-Item "$a\out\libandroid_stub.so" | Select-Object Length,LastWriteTime
