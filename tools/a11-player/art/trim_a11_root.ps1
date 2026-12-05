param(
    [switch]$Apply,
    [string]$HostName = "169.254.0.1",
    [string]$Key = ""
)

$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'

if (!$Key) { $Key = $env:BB_KEY }
if (!$Key) {
    $cand = Get-ChildItem "$env:TEMP\opencode\bb\bb_key*" -File -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -notmatch '\.pub$' } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($cand) { $Key = $cand.FullName }
}
if (!$Key) { throw "No SSH key: set BB_KEY or pass -Key" }

# Keep the home/app test plus the services the current system_server needs.
$keepApp = "A11Home MapProbe ExtShared KeyChain CertInstaller PacProcessor"
$keepPriv = "PermissionController SettingsProvider Shell NetworkStack " +
    "ExtServices TeleService Telecom TelephonyProvider " +
    "LineageSettingsProvider FusedLocation MtpService " +
    "MediaProviderLegacy ExternalStorageProvider PackageInstaller " +
    "NetworkPermissionConfig StatementService " +
    "DynamicSystemInstallationService"

$template = @'
set -e
base=/accounts/devuser/a11art
mkdir -p $base/unused_root/app $base/unused_root/priv-app $base/unused_root/priv-app-disabled
keep_app="__KEEP_APP__"
keep_priv="__KEEP_PRIV__"
for d in $base/root/app/*; do
  [ -d "$d" ] || continue
  b=${d##*/}
  case " $keep_app " in
    *" $b "*) ;;
    *) mv "$d" $base/unused_root/app/ ;;
  esac
done
for d in $base/root/priv-app/*; do
  [ -d "$d" ] || continue
  b=${d##*/}
  case " $keep_priv " in
    *" $b "*) ;;
    *) mv "$d" $base/unused_root/priv-app/ ;;
  esac
done
if [ -d $base/root/priv-app-disabled/SystemUI ]; then
  mv $base/root/priv-app-disabled/SystemUI $base/unused_root/priv-app-disabled/
fi
echo APP_KEPT
ls -1 $base/root/app
echo PRIV_KEPT
ls -1 $base/root/priv-app
echo UNUSED_COUNT
ls -1 $base/unused_root/app | wc -l
ls -1 $base/unused_root/priv-app | wc -l
echo DONE
'@
$script = $template.Replace('__KEEP_APP__', $keepApp).Replace('__KEEP_PRIV__', $keepPriv)

if (!$Apply) {
    Write-Host "Dry run. Would move non-kept app/priv-app dirs to unused_root."
    Write-Host "keep_app=$keepApp"
    Write-Host "keep_priv=$keepPriv"
    return
}

$env:BB_HOST = $HostName
$env:BB_KEY = $Key
$env:BB_TIMEOUT = '120'
& $py "$a\bb.py" root $script
if ($LASTEXITCODE -ne 0) { throw "trim failed" }
