param(
    [Parameter(Mandatory = $true)][string]$Key,
    [string]$Password = $env:BB_DEVICE_PASSWORD
)
# Keep blackberry-connect (and therefore BB10 sshd) alive across drops.
# Set BB_DEVICE_PASSWORD in the environment before running this script.
if (-not $Password) { throw 'Set BB_DEVICE_PASSWORD before running.' }
$jar = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\host_10_3_1_12\win32\x86\usr\lib\Connect.jar'
while ($true) {
    & java -jar $jar 169.254.0.1 -password $Password -sshPublicKey $Key
    Start-Sleep -Seconds 3
}
