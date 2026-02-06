@echo off
REM Build script for LRU Cache Engine on Windows

setlocal enabledelayedexpansion

echo.
echo ╔════════════════════════════════════════════════════════╗
echo ║  LRU Cache Engine - Windows Build Script              ║
echo ╚════════════════════════════════════════════════════════╝
echo.

REM Check if CMake is installed
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake is not installed or not in PATH
    pause
    exit /b 1
)

REM Create build directory
if not exist "build" mkdir build
pushd build

echo [1/3] Configuring CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed
    popd
    pause
    exit /b 1
)

echo.
echo [2/3] Building project...
cmake --build . --config Release
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed
    popd
    pause
    exit /b 1
)

echo.
echo [3/3] Running tests...
cmake --build . --target run_tests
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Tests failed
    popd
    pause
    exit /b 1
)

echo.
echo ╔════════════════════════════════════════════════════════╗
echo ║  Build completed successfully!                         ║
echo ║  Output: ./build/bin/                                  ║
echo ╚════════════════════════════════════════════════════════╝
echo.

popd
pause
