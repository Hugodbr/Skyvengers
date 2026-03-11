@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"

cd %SOURCE_DIRECTORY%
call .\configure_default.bat

cd %SOURCE_DIRECTORY%
call .\script\build.bat %SOURCE_DIRECTORY% debug x64