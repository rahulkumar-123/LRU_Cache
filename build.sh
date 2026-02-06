#!/bin/bash

# Build script for LRU Cache Engine on Linux/macOS

echo ""
echo "╔════════════════════════════════════════════════════════╗"
echo "║  LRU Cache Engine - Unix/Linux Build Script           ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
    echo "ERROR: CMake is not installed"
    exit 1
fi

# Create build directory
mkdir -p build
cd build

echo "[1/3] Configuring CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo "ERROR: CMake configuration failed"
    exit 1
fi

echo ""
echo "[2/3] Building project..."
cmake --build . --parallel
if [ $? -ne 0 ]; then
    echo "ERROR: Build failed"
    exit 1
fi

echo ""
echo "[3/3] Running tests..."
cmake --build . --target run_tests
if [ $? -ne 0 ]; then
    echo "ERROR: Tests failed"
    exit 1
fi

echo ""
echo "╔════════════════════════════════════════════════════════╗"
echo "║  Build completed successfully!                         ║"
echo "║  Output: ./bin/                                        ║"
echo "║  Run examples: ./bin/example_usage                    ║"
echo "╚════════════════════════════════════════════════════════╝"
echo ""
