param(
    [Parameter(Mandatory = $true)][string]$Apk,
    [switch]$Launch,
    [string]$HostName = "169.254.0.1",
    [string]$Key = ""
)

$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$aapt2 = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\aapt2.exe'

if (!(Test-Path $Apk)) { throw "APK not found: $Apk" }
$badging = (& $aapt2 dump badging $Apk 2>&1) -join "`n"
$pkg = [regex]::Match($badging, "package: name='([^']+)'").Groups[1].Value
$act = [regex]::Match($badging, "launchable-activity: name='([^']+)'").Groups[1].Value
$label = [regex]::Match($badging, "application: label='([^']*)'").Groups[1].Value
if (!$pkg) { throw "Could not read package name from $Apk" }
if (!$act) { throw "No launchable activity in $Apk" }

$minSdk = [regex]::Match($badging, "minSdkVersion:'(\d+)'").Groups[1].Value
if ($minSdk -and [int]$minSdk -gt 30) {
    throw "This APK requires minSdk $minSdk; the A11 runtime is API 30"
}
$native = [regex]::Match($badging, "native-code: '([^']*)'").Groups[1].Value
if ($native -and $native -notmatch 'armeabi') {
    throw "This APK has no 32-bit ARM native code: $native"
}

if (!$Key) { $Key = $env:BB_KEY }
if (!$Key) {
    $cand = Get-ChildItem "$env:TEMP\opencode\bb\bb_key*" -File -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -notmatch '\.pub$' } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($cand) { $Key = $cand.FullName }
}
if (!$Key) { throw "No SSH key: set BB_KEY or pass -Key" }

$stage = ($pkg -split '\.')[-1] -replace '[^A-Za-z0-9._-]', '_'
if (!$stage) { $stage = "app" }
$remoteDir = "/accounts/devuser/a11art/root/app/$stage"
$remoteApk = "$remoteDir/$stage.apk"

$env:BB_HOST = $HostName
$env:BB_KEY = $Key
$env:BB_TIMEOUT = '300'

Write-Host "package : $pkg"
Write-Host "activity: $act"
Write-Host "label   : $label"
Write-Host "stage   : $remoteApk"

& $py "$a\bb.py" run "mkdir -p $remoteDir"
if ($LASTEXITCODE -ne 0) { throw "remote mkdir failed" }

& $py "$a\bb.py" put $Apk $remoteApk
if ($LASTEXITCODE -ne 0) { throw "push failed" }

$script = @'
mkdir -p __DIR__
chown -R devuser:devuser __DIR__
chmod 644 __APK__
echo '__PKG__|__ACT__|__APK__' >> /accounts/devuser/a11art/root/app/index.txt
chmod 644 /accounts/devuser/a11art/root/app/index.txt
ls -l __APK__
'@
$script = $script.Replace('__DIR__', $remoteDir).Replace('__APK__', $remoteApk).Replace('__PKG__', $pkg).Replace('__ACT__', $act)
& $py "$a\bb.py" root $script
if ($LASTEXITCODE -ne 0) { throw "staging failed" }

if ($Launch) {
    $uri = "android://$pkg`?activity-name=$act"
    & $py "$a\bb.py" root "echo '$uri' > /dev/shmem/a11_launch_uri; chmod 666 /dev/shmem/a11_launch_uri"
    Write-Host "launch URI written: $uri"
}

Write-Host "staged. Tap the app's BB10 icon, or rerun with -Launch while A11 is up."
