@echo off
cd /d "%~dp0"
echo =========================================
echo    Student Management System - Builder
echo =========================================
echo.
echo Compiling (this may take 1-2 minutes)...
echo.

g++ -std=c++17 -O0 main.cpp Student.cpp FileManager.cpp ConsoleUI.cpp -o sms.exe

if %errorlevel% == 0 (
    echo.
    echo  Build successful! Starting app...
    echo.
    sms.exe
) else (
    echo.
    echo  Build FAILED.
)
pause
