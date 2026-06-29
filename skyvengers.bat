@echo off
setlocal

echo Skyvengers solution script

set architecture=x64

call "%~dp0build_debug_x64.bat" nopause
if errorlevel 1 goto :end

call "%~dp0build_release_x64.bat" nopause
if errorlevel 1 goto :end

:end

start "" "%~dp0tmp\msvc-%architecture%\skyvengers.sln"

echo.
echo Press any key to exit...
pause >nul
