@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"

cd %SOURCE_DIRECTORY%
call .\script\configure.bat %SOURCE_DIRECTORY% x64

:: TODO: specify Debug or Release build
cd %SOURCE_DIRECTORY%
call .\script\build.bat %SOURCE_DIRECTORY% x64 Release