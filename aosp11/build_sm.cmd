@echo off
setlocal
set GCC=C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-g++.exe
set ROOT=C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research
set AOSP=%ROOT%\aosp11
set GEN=%AOSP%\gen
set SRC=%AOSP%\src
set QNX=%ROOT%\tools\qnx-sdk\tools\target_10_2_0_1155\qnx6\usr\include
set BBT=C:\Users\Stanley Williamson\Desktop\Apps for BB10\.sdk\bbndk\target_10_3_1_995\qnx6
set OUT=%ROOT%\tools\a11-player\art\out\smbuild
if not exist "%OUT%" mkdir "%OUT%"
"%GCC%" -c -mthumb -mcpu=cortex-a7 -O2 -std=gnu++17 -fPIC -fno-exceptions -fno-rtti -ffreestanding -fno-builtin -w ^
 -D__ARM__ -D__LITTLEENDIAN__ -D__QNXNTO__ -D__ANDROID__ -D_LIBCPP_HAS_THREAD_API_PTHREAD -DVENDORSERVICEMANAGER ^
 -I"%GEN%\include" -I"%SRC%\libs\binder\include" -I"%SRC%\libutils\include" ^
 -I"%SRC%\\base\\include" -I"%SRC%\libcutils\include" -I"%SRC%\\liblog\\include" -I"%SRC%\\libsystem\\include" ^
 -I"%SRC%\cmds\servicemanager" -I"%SRC%\libcxx\include" -I"%SRC%\libcxxabi\include" ^
 -I"%BBT%\usr\include" -I"%QNX%" ^
 "%SRC%\cmds\servicemanager\ServiceManager.cpp" -o "%OUT%\ServiceManager.o"
if errorlevel 1 exit /b 1
echo SM_OK


