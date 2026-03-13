@echo off
setlocal

echo Skyvengers solution script
echo Enter the target architecture: 
echo   available: x64,   x86  
set /p architecture_input=":"
set architecture=%architecture_input%

set SOURCE_DIRECTORY="%~dp0"
cd %SOURCE_DIRECTORY%
if "%architecture_input%" == "" (
    call .\script\validate.bat
) else (
    call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
)

cd %SOURCE_DIRECTORY%
start .\cbuild\msvc-%architecture%\skyvengers.sln

exit /b 0