param(
    [Parameter(Mandatory = $true)][string]$Script,
    [string]$Key    = "$env:TEMP\opencode\bb\bb_key7",
    [string]$Target = 'devuser@169.254.0.1'
)
# Pipe a ksh script to /base/bin/__root on the v4-rooted Passport.
$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $Key))   { throw "key not found: $Key" }
if (-not (Test-Path -LiteralPath $Script)) { throw "script not found: $Script" }

$opts = @(
    '-o','BatchMode=yes','-o','StrictHostKeyChecking=no','-o','UserKnownHostsFile=NUL',
    '-o','ConnectTimeout=10',
    '-o','HostKeyAlgorithms=+ssh-rsa','-o','PubkeyAcceptedAlgorithms=+ssh-rsa',
    '-o','MACs=+hmac-sha1','-o','KexAlgorithms=+diffie-hellman-group14-sha1',
    '-i',$Key
)

$body = Get-Content -Raw -LiteralPath $Script
$body = $body -replace "`r`n", "`n" -replace "`r", "`n"   # ksh: CR must not reach the device
if (-not $body.EndsWith("`n")) { $body += "`n" }          # __root/ksh needs a newline
$body | & ssh @opts $Target '/base/bin/__root'
exit $LASTEXITCODE
