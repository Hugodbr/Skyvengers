@echo off
:: ===========================================
:: DELETE ALL TEMPORARY FOLDERS AND START FRESH
:: All dependencies src will be deleted
:: Dependencies will be fetched and compiled again
:: All bin, lib, tmp will be deleted
:: ===========================================

:: ===========================================
:: Prevent showing commands
:: ===========================================
SETLOCAL ENABLEDELAYEDEXPANSION

:: -------------------------------------------
:: PATHS
:: -------------------------------------------
set "ROOT_DIR=%~dp0"

:: -------------------------------------------
:: DELETE ALL TEMPORARY FILES
:: -------------------------------------------
echo Deleting all temporary...

set "TASY_ENGINE=%~dp0dependencies\tasy_engine"
set "COMPILEDIR_BIN=%~dp0bin"
set "COMPILEDIR_LIB=%~dp0lib"
set "COMPILEDIR_TMP=%~dp0tmp"
set "COMPILEDIR_ENGINE=%~dp0dependencies\tasy_engine"

:: Delete folders if they exist
if exist "%COMPILEDIR_SDL%" rmdir /s /q "%COMPILEDIR_TASY_ENGINE%"
if exist "%COMPILEDIR_BIN%" rmdir /s /q "%COMPILEDIR_BIN%"
if exist "%COMPILEDIR_LIB%" rmdir /s /q "%COMPILEDIR_LIB%"
if exist "%COMPILEDIR_TMP%" rmdir /s /q "%COMPILEDIR_TMP%"
if exist "%COMPILEDIR_ENGINE%" rmdir /s /q "%COMPILEDIR_ENGINE%"

echo Temporary files deleted.

:: -------------------------------------------
:: BUILD BATCH EXECUTION
:: -------------------------------------------

echo Executing BUILD...
 "%ROOT_DIR%\build.bat"

echo Rebuild done
ENDLOCAL
exit /b 0