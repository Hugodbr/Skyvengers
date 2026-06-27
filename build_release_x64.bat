@echo off
setlocal

set SOURCE_DIRECTORY="%~dp0"
set ENGINE_DIRECTORY=%~dp0deps\ecstasy

set REPO_URL=https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-Skyvengers.git
set BRANCH=main
set REVISION=v0.2.3-sv

if not exist ".git" (
    git init || goto :error_gitinit
    git remote add origin %REPO_URL% || goto :error_gitinit

    git fetch --tags origin %BRANCH% || goto :error_gitinit
    git reset --hard %REVISION% || goto :error_gitinit
    goto :end_gitinit

:error_gitinit
    echo ERROR: Failed to initialize repository. & goto :end
)
:end_gitinit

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

:: Build engine Release if not already built
if not exist "%ENGINE_DIRECTORY%\lib\x64\Release\tasy_engine.lib" (
    echo [skyvengers] Building ECStasy engine ^(Release^)...
    pushd "%ENGINE_DIRECTORY%"
    cmake --build tmp\msvc-x64 --config Release
    if errorlevel 1 ( echo ERROR: Engine build failed. & popd & goto :end )
    popd
)

cd "%~dp0"
call .\script\configure.bat %SOURCE_DIRECTORY% x64
if errorlevel 1 goto :end

cd "%~dp0"
call .\script\build.bat %SOURCE_DIRECTORY% x64 Release

:end
if /I "%~1"=="nopause" goto :eof
echo.
echo Press any key to exit...
pause >nul
