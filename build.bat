@echo off
setlocal enabledelayedexpansion

REM checking for cmake. bail if not there
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo cmake not found in PATH, install it first!
    exit /b 1
)

if not exist "build" mkdir build
pushd build

REM config phase
cmake .. -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% NEQ 0 (
    echo cmake config failed
    popd
    exit /b 1
)

REM actual build
cmake --build . --config Release
if %ERRORLEVEL% NEQ 0 (
    echo build failed
    popd
    exit /b 1
)

echo running tests real quick...
cmake --build . --target run_tests
if %ERRORLEVEL% NEQ 0 (
    echo tests failed!
    popd
    exit /b 1
)

popd

