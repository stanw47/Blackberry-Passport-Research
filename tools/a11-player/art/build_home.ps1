# Build a minimal A11Home APK from out/a11home/src/a11/home/Home.java.
# Usage: .\build_home.ps1
$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$java = 'C:\Program Files\Android\Android Studio\jbr\bin'
$aj = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\platforms\android-36.1\android.jar'
$d8 = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\d8.bat'
$aapt2 = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\aapt2.exe'
$zipalign = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\zipalign.exe'
$apksigner = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\apksigner.bat'
$seven = 'C:\Program Files\7-Zip\7z.exe'
$homedir = Join-Path $a 'out\a11home'
$src = Join-Path $homedir 'src\a11\home\Home.java'
$classes = Join-Path $homedir 'classes'
$dex = Join-Path $homedir 'dex'
$unsigned = Join-Path $homedir 'unsigned.apk'
$aligned = Join-Path $homedir 'aligned.apk'
$outapk = Join-Path $homedir 'A11Home.apk'
$ks = Join-Path $homedir 'debug.keystore'

foreach ($p in @($classes, $dex)) {
    if (Test-Path $p) { Remove-Item $p -Recurse -Force }
    New-Item -ItemType Directory -Path $p | Out-Null
}

& "$java\javac.exe" -source 8 -target 8 -cp $aj -d $classes $src
if ($LASTEXITCODE -ne 0) { throw "javac failed" }

$classesJar = Join-Path $homedir 'classes.jar'
if (Test-Path $classesJar) { Remove-Item $classesJar -Force }
& "$java\jar.exe" cf $classesJar -C $classes .
if ($LASTEXITCODE -ne 0) { throw "class jar failed" }

# D8 the whole jar: Home.class alone omits Home$1 (the click listener),
# which makes the app list throw NoClassDefFoundError at runtime.
& $d8 --min-api 30 --lib $aj --output $dex $classesJar
if ($LASTEXITCODE -ne 0) { throw "d8 failed" }

if (Test-Path $unsigned) { Remove-Item $unsigned -Force }
& $aapt2 link --manifest (Join-Path $homedir 'AndroidManifest.xml') -I $aj --min-sdk-version 30 --target-sdk-version 30 -o $unsigned
if ($LASTEXITCODE -ne 0) { throw "aapt2 link failed" }

Push-Location $dex
& $seven a -tzip $unsigned classes.dex | Out-Null
Pop-Location

if (Test-Path $aligned) { Remove-Item $aligned -Force }
& $zipalign -f 4 $unsigned $aligned
if ($LASTEXITCODE -ne 0) { throw "zipalign failed" }

if (Test-Path $outapk) { Remove-Item $outapk -Force }
& $apksigner sign --ks $ks --ks-key-alias androiddebugkey --ks-pass pass:android --key-pass pass:android --out $outapk $aligned
if ($LASTEXITCODE -ne 0) { throw "apksigner failed" }

Get-Item $outapk | ForEach-Object { "built $($_.FullName) $($_.Length) bytes" }
