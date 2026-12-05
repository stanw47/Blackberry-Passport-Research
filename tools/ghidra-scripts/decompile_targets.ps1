param(
    [Parameter(Mandatory = $true)][string]$Root,
    [Parameter(Mandatory = $true)][string]$OutDir,
    [string]$GhidraHome = 'C:\ghidra_12.2_PUBLIC',
    [string]$JavaHome = 'C:\jdk-25.0.5+8'
)

$env:JAVA_HOME = $JavaHome
$env:Path = "$JavaHome\bin;$env:Path"

New-Item -ItemType Directory -Force $OutDir | Out-Null
$proj = Join-Path $env:TEMP 'opencode\ghidra_proj'
New-Item -ItemType Directory -Force $proj | Out-Null
$scriptDir = $PSScriptRoot

$targets = @(
    'system/bin/binder',
    'system/lib/libbionic.so',
    'system/lib/libgralloc_screen.so',
    'system/lib/libhwcwindow.so',
    'system/lib/libframebuffer_screen.so',
    'system/lib/hw/camera.default.so',
    'system/lib/hw/sensors.default.so',
    'system/lib/hw/gralloc.Adreno.so',
    'system/lib/hw/hwcomposer.default.so',
    'system/lib/hw/audio.primary.default.so',
    'system/lib/hw/audio_policy.default.so',
    'system/lib/hw/bluetooth.default.so',
    'system/lib/hw/gps.default.so',
    'system/lib/hw/power.default.so',
    'system/bin/android_resmgr',
    'system/bin/app_process'
)

foreach ($t in $targets) {
    $bin = Join-Path $Root $t
    if (-not (Test-Path $bin)) {
        Write-Output "SKIP missing $t"
        continue
    }
    $name = ($t -replace '[/\\]', '_')
    $out = Join-Path $OutDir "$name.c"
    Write-Output "=== $t"
    & "$GhidraHome\support\analyzeHeadless.bat" $proj "p_$name" -import $bin `
        -scriptPath $scriptDir -postScript DecompileToFile.java $out -deleteProject 2>&1 |
        Select-String -Pattern 'decompiled |Analysis succeeded|ERROR' |
        ForEach-Object { $_.Line }
}
Write-Output 'ALL DONE'
