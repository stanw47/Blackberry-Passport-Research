@echo off
setlocal
set QH=C:\bbndk_host
set QT=C:\bbndk_target
set QNX_HOST=%QH%
set QNX_TARGET=%QT%
set PATH=%QH%\usr\bin;%PATH%
cd /d "C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art"
"%QH%\usr\bin\qcc.exe" -V4.8.3,gcc_ntoarmv7le -O2 -Wc,-std=gnu99 -Wall -o out\launcher_patcher launcher_patcher.c
if errorlevel 1 exit /b 1
echo LAUNCHER_PATCHER_OK
