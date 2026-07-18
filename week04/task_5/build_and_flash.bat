@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"

:: --- CAU HINH DUONG DAN (Fix loi thieu PATH) ---
set STM32_CLI_PATH=D:\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe

set PROJECT_NAME=stm32f103_aht20_baremetal
set BUILD_DIR=build
set BIN_FILE=%BUILD_DIR%\%PROJECT_NAME%.bin
set LOG_FILE=build.log
set WATCH_MODE=0
if "%~1"=="--watch" set WATCH_MODE=1

echo ===============================================
echo  Build ^& Flash - %PROJECT_NAME% (Ultimate Version - Fixed)
echo ===============================================

:: Kiem tra cong cu
if not exist "%STM32_CLI_PATH%" (
    echo [LOI] Khong tim thay STM32_Programmer_CLI tai: %STM32_CLI_PATH%
    pause
    exit /b 1
)

where arm-none-eabi-gcc >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo [LOI] Khong tim thay arm-none-eabi-gcc trong PATH.
    pause
    exit /b 1
)
echo [INFO] Phien ban trinh bien dich:
arm-none-eabi-gcc --version | findstr /i "gcc"

:: --- Tim ST-Link (Sua loi syntax) ---
echo [INFO] Dang tim kiem thiet bi ST-Link...
set DETECTED_SN=
set TMP_FILE=stlink_check.tmp

:: Chay lenh va ghi ket qua vao file tam
"%STM32_CLI_PATH%" -c port=SWD > %TMP_FILE% 2>&1

:: Doc file tam de tim SN
for /f "tokens=4" %%a in ('findstr /C:"ST-LINK SN" %TMP_FILE%') do (
    set DETECTED_SN=%%a
)

:: Xoa file tam
if exist %TMP_FILE% del %TMP_FILE%

if "%DETECTED_SN%"=="" (
    echo [LOI] Khong tim thay thiet bi ST-Link nao!
    echo       Kiem tra cap USB va nguon board.
    pause
    exit /b 1
)
echo [INFO] Da thay ST-Link: %DETECTED_SN%

:start_process
echo.
echo ===============================================
echo   BAT DAU QUY TRINH 4 BUOC
echo ===============================================

REM --- Buoc 1: Don dep ---
echo [1/4] Don dep build cu...
if exist %BUILD_DIR% (
    rmdir /s /q %BUILD_DIR%
)

REM --- Buoc 2: Cau hinh ---
echo [2/4] Cau hinh CMake (Ghi nhat ky vao %LOG_FILE%)...
cmake -B %BUILD_DIR% -G Ninja > %LOG_FILE% 2>&1
if %ERRORLEVEL% neq 0 (
    echo [LOI] Cau hinh that bai!
    call :show_log_tail
    exit /b 1
)

REM --- Buoc 3: Build ---
echo [3/4] Bien dich...
cmake --build %BUILD_DIR% >> %LOG_FILE% 2>&1
if %ERRORLEVEL% neq 0 (
    echo [LOI] Bien dich that bai!
    call :show_log_tail
    exit /b 1
)

REM --- Kiem tra dung luong firmware (Da khoi phuc) ---
if not exist %BIN_FILE% (
    echo [LOI] Khong tim thay %BIN_FILE%.
    exit /b 1
)
for %%I in ("%BIN_FILE%") do set FILE_SIZE=%%~zI
if %FILE_SIZE% LSS 1024 (
    echo [LOI] Firmware qua nho ^(%FILE_SIZE% bytes^). Co the source rong hoac build loi!
    exit /b 1
)
echo [INFO] Firmware hop le: %FILE_SIZE% bytes.

REM --- Buoc 4: Flash + Reset ---
echo [4/4] Nap firmware ^& Reset...
"%STM32_CLI_PATH%" -c port=SWD sn=%DETECTED_SN% -w %BIN_FILE% 0x08000000 -v -rst
if %ERRORLEVEL% neq 0 (
    echo [LOI] Nap firmware that bai!
    call :show_log_tail
    echo       Kiem tra cap USB / ST-Link / nguon board.
    exit /b 1
)

echo.
echo [THANH CONG] Hoan tat quy trinh!
powershell -c "[console]::beep(1000, 400); [console]::beep(1200, 400)"

REM --- Watch mode ---
if "%WATCH_MODE%"=="1" (
    echo.
    echo [WATCH MODE] Dang theo doi thay doi file code... ^(Bam Ctrl+C de thoat^)
    powershell -command "$watcher = New-Object System.IO.FileSystemWatcher; $watcher.Path = '.\'; $watcher.Filter = '*.c'; $watcher.IncludeSubdirectories = $true; $watcher.WaitForChanged('Changed');"
    goto start_process
)

pause
endlocal
exit /b 0

:show_log_tail
powershell -NoProfile -Command "Get-Content -Path '%LOG_FILE%' -Tail 20"
echo -----------------------------------------------
goto :eof