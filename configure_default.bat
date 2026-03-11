@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"
cd %SOURCE_DIRECTORY%

call .\script\configure.bat %SOURCE_DIRECTORY% debug x64