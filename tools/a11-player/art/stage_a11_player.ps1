param(
    [switch]$Deploy,
    [string]$HostName = "169.254.0.1",
    [string]$Key = ""
)

$ErrorActionPreference = 'Stop'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
if (!$Key) { $Key = $env:BB_KEY }
if (!$Key -and $Deploy) {
    $cand = Get-ChildItem "$env:TEMP\opencode\bb\bb_key*" -File -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -notmatch '\.pub$' } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($cand) { $Key = $cand.FullName }
}
if ($Deploy -and !$Key) { throw "No SSH key: set BB_KEY or pass -Key" }
$stage = "$a\out\a11player_top"
$topTar = "$a\out\a11player_top.tar"
$rootTar = "$a\out\root_backup.tar"
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'

if (!(Test-Path $rootTar)) { throw "missing root backup: $rootTar" }
Remove-Item $stage -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $stage | Out-Null

function CopyTree($src, $dst) {
    New-Item -ItemType Directory -Force $dst | Out-Null
    & robocopy $src $dst /E /NFL /NDL /NJH /NJS /NP | Out-Null
    if ($LASTEXITCODE -ge 8) { throw "robocopy failed $src -> $dst ($LASTEXITCODE)" }
}

# QNX/A11 support libraries
CopyTree "$a\out\androidlibs" "$stage\androidlibs"
CopyTree "$a\out\servlibs" "$stage\servlibs"
CopyTree "$a\out\syslib" "$stage\syslib"
CopyTree "$a\out\stubs" "$stage\stubs"
CopyTree "$a\out\deploy3\libs" "$stage\libs"
# The deploy3 tree is incomplete; overlay the proven fixed runtime libs.
CopyTree "$a\out\fixed" "$stage\libs"
Copy-Item "$a\out\libandroid_servers_stub.so" `
    "$stage\libs\libandroid_servers.so" -Force
# StatsLog.<clinit> loads this before BatteryStatsService.  The stats stubs
# alone are not enough; the fixed JNI library must be on LD_LIBRARY_PATH.
Copy-Item "$a\out\stats\libstats_jni.fixed.so" `
    "$stage\stubs\libstats_jni.so" -Force
# libhwui_r.so is BIND_NOW and needs the real FPDF symbol set; the empty
# stubs/libpdfium.so makes dlopen fail and drops Matrix/graphics back to the
# no-op stub.
Copy-Item "$a\out\libpdfium_stub.so" "$stage\stubs\libpdfium.so" -Force
CopyTree "$a\out\deploy3\shim" "$stage\shim"
CopyTree "$a\out\perm" "$stage\perm"

# The proven runtime libs set.  deploy3 alone is incomplete: the successful
# A11 log loads these from libs and a11compat patches their GOT entries.
foreach ($n in @('libjavacore.so','libicu_jni.so','libopenjdk.so',
                 'libopenjdkjvm.so','libandroidio.so','libcrypto.so')) {
    $src = "$a\out\fixed_extra\$n"
    if (!(Test-Path $src)) { throw "missing fixed runtime lib $src" }
    Copy-Item $src "$stage\libs\$n" -Force
}
foreach ($n in @('libicuuc.so','libicui18n.so','libnativehelper.so',
                 'libexpat.so')) {
    $src = "$a\out\androidlibs\$n"
    if (!(Test-Path $src)) { throw "missing A11 runtime lib $src" }
    Copy-Item $src "$stage\libs\$n" -Force
}
Copy-Item "$a\out\conscrypt\libssl.fixed.so" "$stage\libs\libssl.so" -Force
Copy-Item "$a\out\conscrypt\libjavacrypto.fixed.so" `
    "$stage\libs\libjavacrypto.so" -Force

# The real libinput has InputChannel nativeOpenInputChannelPair; the small
# host stub does not.  Keep the 177 KB A11 libinput in stubs (first in path).
Copy-Item "$a\out\androidlibs\libinput.so" "$stage\stubs\libinput.so" -Force

# Runtime libraries and shim from the last proven deploy.
Copy-Item "$a\out\deploy3\libart.so" "$stage\libart.so" -Force
# out\liba11compat.so is the known-good 2026-11-05 shim (81,324 B).  Do not
# source it from out\a11player_top: that directory is the stage tree and is
# deleted/recreated at the start of this script.
Copy-Item "$a\out\liba11compat.so" "$stage\shim\liba11compat.so" -Force

# Binaries and bridge jar.
# out\a11artprobe is the restored 2026-11-05 known-good binary.  The 720p
# rebuild is preserved as out\a11artprobe.bad720; never stage it.
Copy-Item "$a\out\a11artprobe" "$stage\a11artprobe" -Force
if (Test-Path "$a\out\a11dispd") {
    Copy-Item "$a\out\a11dispd" "$stage\a11dispd" -Force
} else {
    Copy-Item 'C:\a11dispd\a11dispd' "$stage\a11dispd" -Force
}
Copy-Item 'C:\a11shim\a11shell' "$stage\a11shell" -Force
Copy-Item "$a\out\faketest_bridge.jar" "$stage\faketest.jar" -Force

# Boot/player scripts.
foreach ($f in @('run_zygote.sh','a11_boot.sh','a11boot_start.sh','a11_incoming.sh','a11_restore_43.sh')) {
    Copy-Item "$a\$f" "$stage\$f" -Force
}

# Top-level boot classpath jars.  framework/services are the patched ones.
$topJars = @(
    @('framework.nosettings.jar','framework.jar'),
    @('services.oomfix.jar','services.jar'),
    @('ext.jar','ext.jar'),
    @('conscrypt.jar','conscrypt.jar'),
    @('telephony-common.jar','telephony-common.jar'),
    @('ims-common.jar','ims-common.jar'),
    @('voip-common.jar','voip-common.jar'),
    @('android.hidl.base-V1.0-java.jar','android.hidl.base-V1.0-java.jar'),
    @('android.hidl.manager-V1.0-java.jar','android.hidl.manager-V1.0-java.jar'),
    @('android.test.base.jar','android.test.base.jar'),
    @('android.test.mock.jar','android.test.mock.jar'),
    @('android.test.runner.jar','android.test.runner.jar'),
    @('org.apache.http.legacy.jar','org.apache.http.legacy.jar'),
    @('framework-atb-backward-compatibility.jar','framework-atb-backward-compatibility.jar'),
    @('framework-tethering.jar','framework-tethering.jar'),
    @('framework-wifi.jar','framework-wifi.jar'),
    @('framework-statsd.jar','framework-statsd.jar'),
    @('android.net.ipsec.ike.jar','android.net.ipsec.ike.jar'),
    @('ethernet-service.jar','ethernet-service.jar')
)
foreach ($j in $topJars) {
    $src = Join-Path "$a\out\jars" $j[0]
    if (!(Test-Path $src)) { throw "missing jar $src" }
    Copy-Item $src (Join-Path $stage $j[1]) -Force
}

# ART apex layout: core jars + boot images + ART libs.
$apex = "$stage\apexroot\com.android.art"
New-Item -ItemType Directory -Force "$apex\javalib", "$apex\javalib\arm", `
    "$apex\lib", "$stage\proc_self_task" | Out-Null
foreach ($j in @('core-oj.jar','core-libart.jar','core-icu4j.jar','okhttp.jar','bouncycastle.jar','apache-xml.jar')) {
    Copy-Item "$a\out\jars\$j" "$apex\javalib\$j" -Force
}
# The runtime resolves the ISA-specific boot images under javalib/arm.
Copy-Item "$a\out\image\*" "$apex\javalib\arm\" -Force
Copy-Item "$a\out\image\*" "$apex\javalib\" -Force
Copy-Item "$a\out\deploy3\libs\libart.so" "$apex\lib\libart.so" -Force
Copy-Item "$a\out\deploy3\libs\libartbase.so" "$apex\lib\libartbase.so" -Force

Get-ChildItem $stage -Recurse -File | ForEach-Object { $_.IsReadOnly = $false }
$size = (Get-ChildItem $stage -Recurse -File | Measure-Object Length -Sum).Sum
Write-Host ("staged top tree: {0:N0} bytes ({1:N1} MB)" -f $size, ($size / 1MB))

if (Test-Path $topTar) { Remove-Item $topTar -Force }
& tar.exe -cf $topTar -C $stage .
if ($LASTEXITCODE -ne 0) { throw "tar failed" }
Write-Host ("top tar: {0:N0} bytes" -f (Get-Item $topTar).Length)

if ($Deploy) {
    $env:BB_HOST = $HostName
    $env:BB_KEY = $Key
    $env:BB_TIMEOUT = '900'
    & $py "$a\bb.py" run 'mkdir -p /accounts/devuser/a11art'
    & $py "$a\bb.py" put $rootTar /accounts/devuser/a11art/root.tar
    & $py "$a\bb.py" put $topTar /accounts/devuser/a11art/top.tar
    & $py "$a\bb.py" run 'cd /accounts/devuser/a11art; tar -xf root.tar; tar -xf top.tar; chmod 755 a11artprobe a11dispd a11shell a11_boot.sh run_zygote.sh a11_incoming.sh a11_restore_43.sh; echo extracted; ls -ld root androidlibs servlibs syslib stubs libs shim apexroot; ls -l a11artprobe a11dispd a11shell faketest.jar framework.jar services.jar'
    Write-Host "deployed /accounts/devuser/a11art"
}
