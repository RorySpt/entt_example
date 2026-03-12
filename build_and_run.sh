#!/bin/bash
# Build and run the EnTT example

set -e

BUILD_DIR="build"
CMAKE_OPTIONS="-DUSE_SYSTEM_ENTT=OFF"

echo "Creating build directory..."
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "Configuring with CMake..."
cmake .. $CMAKE_OPTIONS

echo "Building..."
cmake --build . --config Release

echo "Running example..."
if [[ "$OSTYPE" == "msys" || "$OSTYPE" == "cygwin" ]]; then
    ./Release/entt_example.exe
else
    ./entt_example
fi