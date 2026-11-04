# Rebuild the generated libandroid_servers.so stub from services.jar.
# The stub's waitForAlarm must sleep, otherwise AlarmManagerService spins.
# Usage: .\build_servers_stub.ps1
$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$bin = 'C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin'
$jar = "$a\out\jars\services.jar"
$src = "$a\out\servers_stub.c"
$obj = "$a\out\servers_stub.o"
$so = "$a\out\libandroid_servers_stub.so"

if (!(Test-Path $jar)) { throw "missing $jar" }
& $py "$a\gen_servers_stub.py" $jar $src
if ($LASTEXITCODE -ne 0) { throw "generator failed" }

& "$bin\arm-none-eabi-gcc.exe" -c -fPIC -nostdlib -o $obj $src
if ($LASTEXITCODE -ne 0) { throw "compile failed" }

& "$bin\arm-none-eabi-ld.exe" -shared -soname libandroid_servers.so -o $so $obj
if ($LASTEXITCODE -ne 0) { throw "link failed" }

Get-Item $so | ForEach-Object { "built $($_.FullName) $($_.Length) bytes" }
& "$bin\arm-none-eabi-nm.exe" -D $so | Select-String -Pattern 'JNI_OnLoad|nanosleep' | ForEach-Object { $_.Line }
