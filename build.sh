#!/bin/bash

# Kokkos Matrix Multiplication Demo Build Script

set -e

echo "Building Kokkos Matrix Multiplication Demo..."
echo "============================================="

# Set OpenMP environment variables if libomp is installed via Homebrew
if [ -d "/opt/homebrew/opt/libomp" ]; then
    export LDFLAGS="-L/opt/homebrew/opt/libomp/lib"
    export CPPFLAGS="-I/opt/homebrew/opt/libomp/include"
    echo "Found libomp, setting environment variables for OpenMP"
fi

# Create build directory
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Clean previous build if it exists
if [ -f "CMakeCache.txt" ]; then
    echo "Cleaning previous build..."
    rm -rf *
fi

# Configure with CMake
echo "Configuring build..."
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build the project
echo "Building project..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

echo "Build completed successfully!"
echo ""
echo "To run the demo:"
echo "  cd build"
echo "  ./matrix_mult_demo"
