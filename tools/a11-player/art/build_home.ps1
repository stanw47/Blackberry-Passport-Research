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
$home = Join-Path $a 'out\a11home'
$src = Join-Path $home 'src\a11\home\Home.java'
$classes = Join-Path $home 'classes'
$dex = Join-Path $home 'dex'
$unsigned = Join-Path $home 'unsigned.apk'
$aligned = Join-Path $home 'aligned.apk'
$outapk = Join-Path $home 'A11Home.apk'
$ks = Join-Path $home 'debug.keystore'

foreach ($p in @($classes, $dex)) {
    if (Test-Path $p) { Remove-Item $p -Recurse -Force }
    New-Item -ItemType Directory -Path $p | Out-Null
}

& "$java\javac.exe" -source 8 -target 8 -cp $aj -d $classes $src
if ($LASTEXITCODE -ne 0) { throw "javac failed" }

& $d8 --min-api 30 --lib $aj --output $dex (Join-Path $classes 'a11\home\Home.class')
if ($LASTEXITCODE -ne 0) { throw "d8 failed" }

if (Test-Path $unsigned) { Remove-Item $unsigned -Force }
& $aapt2 link --manifest (Join-Path $home 'AndroidManifest.xml') -I $aj --min-sdk-version 30 --target-sdk-version 30 -o $unsigned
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
