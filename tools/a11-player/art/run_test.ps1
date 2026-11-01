# Start one boot, wait, fetch the log and print the useful markers.
# Usage: .\run_test.ps1 -Log zy420.txt -Wait 560
param(
    [string]$Log = 'zy420.txt',
    [int]$Wait = 560
)

$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$env:BB_KEY = 'C:\Users\Stanley Williamson\AppData\Local\Temp\opencode\bb\bb_key15'
$env:BB_TIMEOUT = '60'

& $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; sleep 1; echo killed' 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" run "cd /accounts/devuser/a11art; (A11_REG_ASSETS=1 sh run_zygote.sh zygote > $Log 2>&1 &); echo started" 2>&1 | Select-Object -Last 1
Start-Sleep -Seconds $Wait
& $py "$a\bb.py" get "/accounts/devuser/a11art/$Log" "$a\out\$Log" 2>&1 | Select-Object -Last 1

$l = Get-Content "$a\out\$Log" -ErrorAction SilentlyContinue
"lines=$($l.Count)"
$l | Select-String -Pattern 'SCCREATE|JX android/|CHILDREG: extra' | Select-Object -First 5 | ForEach-Object { $_.Line }

foreach ($p in @('SAFE sig=', 'terminated SIGBUS', 'terminated SIGSEGV', 'ART-FATAL',
                 'Failure starting system services', 'Failure starting core service',
                 'Phase 500', 'Phase 550', 'Phase 600', 'startHomeActivity',
                 'GOODBYE', 'WATCHDOG KILLING')) {
    $h = $l | Select-String -Pattern $p | Select-Object -First 1
    if ($h) { "$p : line $($h.LineNumber): $($h.Line)" } else { "$p : none" }
}

"--- last timings ---"
$l | Select-String -Pattern 'SystemServerTiming: (Start|OnBootPhase)' | Select-Object -Last 10 | ForEach-Object { "$($_.LineNumber): $($_.Line)" }

$i = ($l | Select-String -Pattern 'main stack trace' | Select-Object -First 1).LineNumber
if ($i) {
    "--- watchdog stack ---"
    $l | Select-Object -Skip $i -First 14 | ForEach-Object { $_ }
}
