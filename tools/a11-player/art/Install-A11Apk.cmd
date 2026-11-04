@echo off
setlocal
if "%~1"=="" (
    echo Drag an Android APK onto this file to stage and launch it on the A11 runtime.
    pause
    exit /b 1
)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0install_apk.ps1" -Apk "%~1" -Launch
pause
