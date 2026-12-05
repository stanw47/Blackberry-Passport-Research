param(
    [string]$Key = "$env:TEMP\opencode\bb\bb_key7"
)
# Push asrw/phase1 and install the benign boot addon.
$ErrorActionPreference = 'Stop'
$here = 'C:\Users\STANLE~1\Desktop\BL435D~1\tools\SE09F1~1'  # 8.3 path: sftp chokes on spaces
if (-not (Test-Path -LiteralPath $Key)) { throw "key not found: $Key" }

$opts = @(
    '-o','BatchMode=yes','-o','StrictHostKeyChecking=no','-o','UserKnownHostsFile=NUL',
    '-o','ConnectTimeout=10',
    '-o','HostKeyAlgorithms=+ssh-rsa','-o','PubkeyAcceptedAlgorithms=+ssh-rsa',
    '-o','MACs=+hmac-sha1','-o','KexAlgorithms=+diffie-hellman-group14-sha1',
    '-i',$Key
)

@(
    "put $here\asrw /accounts/devuser/asrw",
    "put $here\phase1 /accounts/devuser/phase1",
    "put $here\start.sh /var/rootdata/kexecboot-start.sh"
) -join "`n" | & sftp @opts devuser@169.254.0.1
if ($LASTEXITCODE -ne 0) { throw "sftp failed" }

$script = Join-Path $env:TEMP 's75-install-addon.sh'
@'
chmod 755 /accounts/devuser/asrw /accounts/devuser/phase1
mkdir -p /var/addons/kexecboot/init
cp /var/rootdata/kexecboot-start.sh /var/addons/kexecboot/init/start.sh
chmod 755 /var/addons/kexecboot/init/start.sh
ls -l /accounts/devuser/asrw /accounts/devuser/phase1 /var/addons/kexecboot/init/start.sh
'@ | Set-Content -LiteralPath $script -Encoding ASCII

& (Join-Path $here 'run-root.ps1') -Script $script -Key $Key
