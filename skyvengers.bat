@echo off
setlocal

echo Skyvengers solution script
@REM echo Enter the target architecture: 
@REM echo   available: x64,   x86  
@REM set /p architecture_input=":"
@REM set architecture=x%architecture_input:~-2%
set architecture=x64

set SOURCE_DIRECTORY="%~dp0"
cd %SOURCE_DIRECTORY%
@REM if "%architecture_input%" == "" (
@REM     call .\script\validate.bat
@REM ) else (
@REM     call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
@REM )

call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%

cd %SOURCE_DIRECTORY%
start .\cbuild\msvc-%architecture%\skyvengers.sln

exit /b 0