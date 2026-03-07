#!/bin/bash
set -e

# check for cmake first so we don't blow up randomly later
if ! command -v cmake &> /dev/null; then
    echo "cmake not found. please install it."
    exit 1
fi

mkdir -p build
# cd into build dir before doing anything 
cd build

# setup config
cmake .. -DCMAKE_BUILD_TYPE=Release
# build it
cmake --build . --parallel

echo "running tests real quick to make sure we didn't break anything..."
cmake --build . --target run_tests

