@echo off
setlocal

echo Skyvengers solution script

set architecture=x64
set SOURCE_DIRECTORY="%~dp0"
set ENGINE_DIRECTORY=%~dp0deps\ecstasy

:: Ensure engine submodule is present
git -C "%~dp0." submodule update --init --recursive
if errorlevel 1 ( echo ERROR: Failed to initialize engine submodule. & goto :end )

:: Configure engine if not already configured
if not exist "%ENGINE_DIRECTORY%\tmp\msvc-x64\ecstasy.sln" (
    echo [skyvengers] Configuring ECStasy engine...
    pushd "%ENGINE_DIRECTORY%"
    cmake --preset msvc-x64
    if errorlevel 1 ( echo ERROR: Engine configure failed. & popd & goto :end )
    popd
)

:: Build engine Debug if not already built
if not exist "%ENGINE_DIRECTORY%\lib\x64\Debug\tasy_engine.lib" (
    echo [skyvengers] Building ECStasy engine ^(Debug^)...
    pushd "%ENGINE_DIRECTORY%"
    cmake --build tmp\msvc-x64 --config Debug
    if errorlevel 1 ( echo ERROR: Engine build failed. & popd & goto :end )
    popd
)

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% %architecture%
if errorlevel 1 goto :end

start "" "%~dp0tmp\msvc-%architecture%\skyvengers.sln"

:end
echo.
echo Press any key to exit...
pause >nul
