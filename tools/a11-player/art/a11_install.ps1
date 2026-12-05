param(
    [Parameter(Mandatory = $true)][string]$Apk,
    [string]$Package = "",
    [string]$Activity = "",
    [switch]$NoLaunch,
    [string]$HostName = "169.254.0.1",
    [string]$Key = ""
)

$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$aapt = 'C:\Users\Stanley Williamson\AppData\Local\Android\Sdk\build-tools\36.1.0\aapt2.exe'
$localInstall = Join-Path $a 'a11_install.sh'
$localStart = Join-Path $a 'a11_start_player.sh'

if (!(Test-Path $Apk)) { throw "APK not found: $Apk" }
if (!(Test-Path $aapt)) { throw "aapt2 not found: $aapt" }

$badging = (& $aapt dump badging $Apk 2>&1) -join "`n"
if (!$Package) {
    $Package = [regex]::Match($badging, "package: name='([^']+)'").Groups[1].Value
}
if (!$Activity) {
    $Activity = [regex]::Match($badging, "launchable-activity: name='([^']+)'").Groups[1].Value
}
$label = [regex]::Match($badging, "application: label='([^']*)'").Groups[1].Value
$minSdk = [regex]::Match($badging, "sdkVersion:'(\d+)'").Groups[1].Value
$native = [regex]::Match($badging, "native-code: ([^\r\n]*)").Groups[1].Value
if (!$Package) { throw "Could not read package name from $Apk" }
if (!$Activity) { throw "No launchable activity in $Apk" }
if ($minSdk -and [int]$minSdk -gt 30) {
    throw "APK requires minSdk $minSdk; the A11 player is API 30"
}
if ($native -and $native -notmatch 'armeabi') {
    throw "APK has no 32-bit ARM native code: $native"
}

if (!$Key) { $Key = $env:BB_KEY }
if (!$Key) {
    $cand = Get-ChildItem "$env:TEMP\opencode\bb\bb_fresh*" -File -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -notmatch '\.pub$' } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($cand) { $Key = $cand.FullName }
}
if (!$Key) { throw "No SSH key: set BB_KEY or pass -Key" }

$env:BB_HOST = $HostName
$env:BB_KEY = $Key
$env:BB_TIMEOUT = '300'

Write-Host "package : $Package"
Write-Host "activity: $Activity"
Write-Host "label   : $label"
Write-Host "minSdk  : $minSdk"
Write-Host "native  : $native"

$incoming = "/accounts/devuser/a11art/incoming/$Package.apk"
& $py "$a\bb.py" run 'mkdir -p /accounts/devuser/a11art/incoming; echo READY'
if ($LASTEXITCODE -ne 0) { throw "remote mkdir failed" }

& $py "$a\bb.py" put $localInstall '/accounts/devuser/a11art/a11_install.sh'
& $py "$a\bb.py" put $localStart '/accounts/devuser/a11art/a11_start_player.sh'
& $py "$a\bb.py" put $Apk $incoming
if ($LASTEXITCODE -ne 0) { throw "APK upload failed" }

& $py "$a\bb.py" run "cd /accounts/devuser/a11art; chmod 755 a11_install.sh a11_start_player.sh; chmod 644 '$incoming'; sh a11_install.sh '$Package' '$Activity' '$incoming'"
if ($LASTEXITCODE -ne 0) { throw "remote staging failed" }

if (!$NoLaunch) {
    $uri = "android://$Package`?activity-name=$Activity"
    & $py "$a\bb.py" run "echo '$uri' > /dev/shmem/a11_launch_uri; chmod 666 /dev/shmem/a11_launch_uri; cd /accounts/devuser/a11art; sh a11_start_player.sh"
    if ($LASTEXITCODE -ne 0) { throw "player start failed" }
    Write-Host "launch URI: $uri"
    Write-Host "player started. Watch /accounts/devuser/a11art/zy_boot.txt and a11dispd.log."
} else {
    Write-Host "staged only; launch with -NoLaunch omitted."
}
