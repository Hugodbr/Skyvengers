@echo off
setlocal

set SOURCE_DIRECTORY="%~1"
set PLATFORM=%~2
set CONFIG=Debug

:: Ensure cmake is on PATH; try the two most common Windows install locations
where cmake >nul 2>&1
if errorlevel 1 (
    if exist "C:\Program Files\CMake\bin\cmake.exe" (
        set "PATH=%PATH%;C:\Program Files\CMake\bin"
    ) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" (
        set "PATH=%PATH%;C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin"
    ) else (
        echo [configure.bat] ERROR: cmake not found. Add cmake to PATH or install it from https://cmake.org
        exit /b 1
    )
    echo [configure.bat] cmake added to PATH
)

cd "%~dp0"
call .\validate.bat %PLATFORM% %CONFIG%

cd %SOURCE_DIRECTORY%
cmake --preset msvc-%PLATFORM%