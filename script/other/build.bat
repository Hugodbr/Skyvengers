@echo off

:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION


:: -------------------------------------------
:: PATHS
:: -------------------------------------------
set "COMPILEDIR_SDL=%~dp0dependencies"

echo Executing SDL...
call "%COMPILEDIR_SDL%\tasy_engine_setup.bat" %~dp0

echo All process done
ENDLOCAL

exit /b 0