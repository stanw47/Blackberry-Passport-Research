$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$q = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include'
$bbt = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$defs = @('-D__ARM__', '-D__LITTLEENDIAN__', '-D__QNXNTO__')

foreach ($src in @('pstack', 'alrm')) {
    & "$bin\arm-none-eabi-gcc.exe" -c -marm -mcpu=cortex-a7 -O2 -std=gnu99 `
        -ffreestanding -fno-builtin -fPIC -Wall @defs -I $q `
        -I "$bbt\usr\include" "$a\$src.c" -o "$a\out\$src.o" 2>&1 |
        Out-File "$a\out\build_$src.log" -Encoding utf8
    if ($LASTEXITCODE -ne 0) {
        Get-Content "$a\out\build_$src.log" | Select-Object -Last 15
        exit 1
    }
    & "$bin\arm-none-eabi-ld.exe" -pie -z now --allow-shlib-undefined `
        --dynamic-linker=/usr/lib/ldqnx.so.2 -e _start -o "$a\out\$src" `
        "$a\out\start_min.o" "$a\out\note.o" "$a\out\$src.o" `
        -L "$a\stub" -L "$bbt\armle-v7\usr\lib" -l:libc.so.3 2>&1 |
        Out-File "$a\out\build_${src}_link.log" -Encoding utf8
    if ($LASTEXITCODE -ne 0) {
        Get-Content "$a\out\build_${src}_link.log" | Select-Object -Last 15
        exit 1
    }
    Get-Item "$a\out\$src" | Select-Object Name, Length, LastWriteTime
}
