param(
    [string]$Name     = 'bb_key',
    [string]$Password = $env:BB_DEVICE_PASSWORD,
    [string]$OutDir   = "$env:TEMP\opencode\bb"
)
# Push a fresh SSH key to 4455 and leave blackberry-connect running detached.
# BB10 drops the tunnel on reboot, so a new key is required each boot.
# Set BB_DEVICE_PASSWORD in the environment before running this script.
$ErrorActionPreference = 'Stop'
if (-not $Password) { throw 'Set BB_DEVICE_PASSWORD before running.' }
$jar = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\host_10_3_1_12\win32\x86\usr\lib\Connect.jar'
$key = Join-Path $OutDir $Name
$pub = "$key.pub"
$clean = "$key.clean.pub"

Get-CimInstance Win32_Process -Filter "name='java.exe'" -ErrorAction SilentlyContinue |
    ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue }

if (-not (Test-Path -LiteralPath $key)) {
    & ssh-keygen -t rsa -b 4096 -N '""' -C $Name -f $key | Out-Null
}
$p = (Get-Content -Raw $pub).Trim() -split '\s+'
"$($p[0]) $($p[1])" | Set-Content -NoNewline $clean

$cmdline = "java -jar `"$jar`" 169.254.0.1 -password $Password -sshPublicKey `"$clean`""
$r = Invoke-CimMethod -ClassName Win32_Process -MethodName Create -Arguments @{ CommandLine = $cmdline }
if ($r.ReturnValue -ne 0) { throw "Win32_Process.Create failed: $($r.ReturnValue)" }
Start-Sleep -Seconds 12
Write-Host "key=$key"
Write-Host "connect pid=$($r.ProcessId)"
