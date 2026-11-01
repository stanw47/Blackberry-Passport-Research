$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$gdb = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\host_10_3_1_12\win32\x86\usr\bin\ntoarm-gdb.exe'
$env:BB_KEY = 'C:\Users\Stanley Williamson\AppData\Local\Temp\opencode\bb\bb_key15'
$env:BB_TIMEOUT = '30'
$log = 'zy419.txt'

& $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; sleep 1; echo killed' 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" run "cd /accounts/devuser/a11art; (A11_REG_ASSETS=1 sh run_zygote.sh zygote > $log 2>&1 &); echo started" 2>&1 | Select-Object -Last 1

# Wait until the system_server child exists (two a11artprobe processes),
# then until StartWindowManagerService appears in the log.
$child = 0
for ($i = 0; $i -lt 60 -and $child -eq 0; $i++) {
    Start-Sleep -Seconds 10
    $out = & $py "$a\bb.py" run 'pidin ar 2>/dev/null | grep a11artprobe' 2>&1
    $pids = @($out | ForEach-Object { if ($_ -match '^\s*(\d+)\s+\./a11artprobe') { [int64]$Matches[1] } })
    if ($pids.Count -ge 2) { $child = $pids[1] }
}
"child=$child after $($i*10)s"

if ($child -ne 0) {
    # Wait for WMS to start, then attach immediately (before the watchdog).
    $ready = $false
    for ($j = 0; $j -lt 40 -and -not $ready; $j++) {
        Start-Sleep -Seconds 5
        $hit = & $py "$a\bb.py" run "grep -c 'StartWindowManagerService' /accounts/devuser/a11art/$log" 2>&1
        $n = 0
        [void][int]::TryParse(($hit | Select-Object -Last 1), [ref]$n)
        if ($n -gt 0) { $ready = $true }
    }
    "wms=$ready after $($j*5)s"
    $cmds = @"
set confirm off
set pagination off
target qnx 169.254.0.1:8000
attach $child
info registers pc lr sp
thread apply all bt 6
detach
quit
"@
    Set-Content "$a\out\gdb419a.txt" $cmds -NoNewline
    & $gdb -q -batch -x "$a\out\gdb419a.txt" 2>&1 | Select-Object -Last 90
    Start-Sleep -Seconds 20
    Set-Content "$a\out\gdb419b.txt" $cmds -NoNewline
    & $gdb -q -batch -x "$a\out\gdb419b.txt" 2>&1 | Select-Object -Last 60
}
