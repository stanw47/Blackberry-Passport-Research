$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$java = 'C:\Program Files\Android\Android Studio\jbr\bin'
$d8 = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\d8.bat'
$seven = 'C:\Program Files\7-Zip\7z.exe'
$classes = "$a\out\a11helper_classes"
$dexdir = "$a\out\a11helper_dex"
$jar = "$a\out\a11helper.jar"
Remove-Item $classes,$dexdir -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $classes,$dexdir | Out-Null
& "$java\javac.exe" -source 8 -target 8 -d $classes "$a\a11helper\src\a11\JniHelper.java" 2>&1 | Select-Object -Last 3
if ($LASTEXITCODE -ne 0) { exit 1 }
& "$java\jar.exe" cf "$a\out\a11helper_classes.jar" -C $classes .
& $d8 --min-api 30 --output $dexdir "$a\out\a11helper_classes.jar" 2>&1 | Select-Object -Last 2
if ($LASTEXITCODE -ne 0) { exit 1 }
$tmp = "$env:TEMP\a11helper_jar"
Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $tmp | Out-Null
Copy-Item "$dexdir\classes.dex" "$tmp\classes.dex"
if (Test-Path $jar) { Remove-Item $jar -Force }
Push-Location $tmp
& $seven a -tzip $jar classes.dex 2>&1 | Select-Object -Last 1
Pop-Location
Get-Item $jar | Select-Object Length,LastWriteTime
