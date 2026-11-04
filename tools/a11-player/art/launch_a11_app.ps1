param(
    [Parameter(Mandatory = $true)][string]$Package,
    [Parameter(Mandatory = $true)][string]$Activity,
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

$uri = "android://$Package`?activity-name=$Activity"
$env:BB_HOST = $HostName
$env:BB_KEY = $Key
$env:BB_TIMEOUT = '60'

& $py "$a\bb.py" root "echo '$uri' > /dev/shmem/a11_launch_uri; chmod 666 /dev/shmem/a11_launch_uri; cat /dev/shmem/a11_launch_uri"
if ($LASTEXITCODE -ne 0) { throw "launch URI write failed" }
Write-Host "launch URI: $uri"
