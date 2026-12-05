# Build A11Bridge.java into out/faketest_bridge.jar (dex, min-api 30).
# Usage: .\build_bridge.ps1
$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$java = 'C:\Program Files\Android\Android Studio\jbr\bin'
$aj = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\platforms\android-36.1\android.jar'
$d8 = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\d8.bat'
$seven = 'C:\Program Files\7-Zip\7z.exe'

# FakeServiceManager uses the hidden IServiceManager AIDL, so compile it
# against the minimal astub sources instead of android.jar.  It is part of the
# same boot-classpath jar as A11Bridge.
$astubs = "$a\out\astubs_classes"
if (!(Test-Path $astubs)) { New-Item -ItemType Directory -Force $astubs | Out-Null }
$astubSrc = Get-ChildItem "$a\out\astubs" -Recurse -File -Filter '*.java' |
    ForEach-Object { $_.FullName }
& "$java\javac.exe" -source 8 -target 8 -d $astubs $astubSrc 2>&1 | Select-Object -Last 1
& "$java\javac.exe" -source 8 -target 8 -cp "$astubs;$a\out\faketest_classes" `
    -d "$a\out\faketest_classes" "$a\FakeServiceManager.java" 2>&1 | Select-Object -Last 1
"fsm=$LASTEXITCODE"

& "$java\javac.exe" -source 8 -target 8 -cp "$aj;$a\out\faketest_classes" -d "$a\out\faketest_classes" "$a\A11Bridge.java" "$a\A11FakeKeyStore.java" 2>&1 | Select-Object -Last 3
"javac=$LASTEXITCODE"
if ($LASTEXITCODE -ne 0) { exit 1 }

if (Test-Path "$a\out\faketest_bridge_classes.jar") { Remove-Item "$a\out\faketest_bridge_classes.jar" -Force }
& "$java\jar.exe" cf "$a\out\faketest_bridge_classes.jar" -C "$a\out\faketest_classes" .

if (Test-Path "$a\out\faketest_dex_bridge") { Remove-Item "$a\out\faketest_dex_bridge" -Recurse -Force }
New-Item -ItemType Directory -Path "$a\out\faketest_dex_bridge" | Out-Null
& $d8 --min-api 30 --lib $aj --output "$a\out\faketest_dex_bridge" "$a\out\faketest_bridge_classes.jar" 2>&1 | Select-Object -Last 1

$tmp = "$env:TEMP\a11bridgejar_build"
if (Test-Path $tmp) { Remove-Item $tmp -Recurse -Force }
New-Item -ItemType Directory -Path $tmp | Out-Null
Copy-Item "$a\out\faketest_dex_bridge\classes.dex" "$tmp\classes.dex"
if (Test-Path "$a\out\faketest_bridge.jar") { Remove-Item "$a\out\faketest_bridge.jar" -Force }
Push-Location $tmp
& $seven a -tzip "$a\out\faketest_bridge.jar" classes.dex 2>&1 | Select-Object -Last 1
Pop-Location
Get-Item "$a\out\faketest_bridge.jar" | Select-Object Length
