# Deploy the locally built probe/compat plus the full staged system app set.
# Requires the probe to be stopped (it holds /accounts files).
$ErrorActionPreference = 'Continue'
$a = 'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
$py = 'C:\Users\Stanley Williamson\AppData\Local\Programs\Python\Python311\python.exe'
$env:BB_KEY = 'C:\Users\Stanley Williamson\AppData\Local\Temp\opencode\bb\bb_key15'
$env:BB_TIMEOUT = '900'

& $py "$a\bb.py" run 'slay -f -s 9 a11artprobe 2>/dev/null; sleep 1; echo killed' 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" put "$a\out\liba11compat.so" /accounts/devuser/a11art/shim/liba11compat.so 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" put "$a\out\a11artprobe" /accounts/devuser/a11art/a11artprobe 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" put "$a\out\fullapps.tar" /accounts/devuser/a11art/fullapps.tar 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" put "$a\out\extra_etc.tar" /accounts/devuser/a11art/extra_etc.tar 2>&1 | Select-Object -Last 1
& $py "$a\bb.py" run 'cd /accounts/devuser/a11art/root; tar -xf ../fullapps.tar && echo EXTRACTED; tar -xf ../extra_etc.tar && echo ETCEXTRACTED; ls priv-app | wc -l; ls app | wc -l' 2>&1 | Select-Object -Last 5
