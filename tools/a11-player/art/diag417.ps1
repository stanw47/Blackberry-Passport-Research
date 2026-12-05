$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$env:BB_KEY = 'C:\Users\Stanley Williamson\AppData\Local\Temp\opencode\bb\bb_key15'
$env:BB_TIMEOUT = '30'

& $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; sleep 1; echo killed' 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" run "cd /accounts/devuser/a11art; (A11_REG_ASSETS=1 sh run_zygote.sh zygote > zy417.txt 2>&1 &); echo started" 2>&1 | Select-Object -Last 1
Start-Sleep -Seconds 205

$out = & $py "$a\bb.py" run 'pidin ar 2>/dev/null | grep a11artprobe' 2>&1
$pids = @($out | ForEach-Object { if ($_ -match '^\s*(\d+)\s+\./a11artprobe') { [int64]$Matches[1] } })
"pids=$($pids -join ',')"
$child = 0
if ($pids.Count -ge 2) { $child = $pids[1] } elseif ($pids.Count -eq 1) { $child = $pids[0] }
"child=$child"

if ($child -ne 0) {
    & $py "$a\bb.py" run "pidin -p $child 2>&1 | sed -n '1,20p'" 2>&1 | Select-Object -Last 22
    $gdb = 'C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\host_10_3_1_12\win32\x86\usr\bin\ntoarm-gdb.exe'
    $cmds = @"
set confirm off
set pagination off
target qnx 169.254.0.1:8000
attach $child
info registers pc lr sp
bt
info threads
thread apply all bt 6
detach
quit
"@
    Set-Content "$a\out\gdb417.txt" $cmds -NoNewline
    & $gdb -q -batch -x "$a\out\gdb417.txt" 2>&1 | Select-Object -Last 80
}

& $py "$a\bb.py" get /accounts/devuser/a11art/zy417.txt "$a\out\zy417.txt" 2>&1 | Select-Object -Last 1
$l = Get-Content "$a\out\zy417.txt" -ErrorAction SilentlyContinue
"lines=$($l.Count)"
$l | Select-String -Pattern 'JX android/|WATCHDOG KILLING|GOODBYE' | Select-Object -First 4 | ForEach-Object { $_.Line }
