#!/bin/bash

# Kokkos CUDA Setup Script for Desktop with RTX 2060
# This script configures and builds Kokkos with CUDA support

echo "Kokkos CUDA Build Setup for RTX 2060"
echo "====================================="

# Check if CUDA is available
if command -v nvcc &> /dev/null; then
    echo "✓ CUDA compiler found: $(nvcc --version | grep 'release')"
else
    echo "❌ CUDA compiler not found!"
    echo "Please install CUDA Toolkit from: https://developer.nvidia.com/cuda-downloads"
    exit 1
fi

# Check if NVIDIA driver supports CUDA
if command -v nvidia-smi &> /dev/null; then
    echo "✓ NVIDIA driver found:"
    nvidia-smi --query-gpu=name,driver_version,cuda_version --format=csv,noheader,nounits
else
    echo "❌ NVIDIA driver not found!"
    echo "Please install NVIDIA drivers"
    exit 1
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

echo ""
echo "Configuring build with CUDA support..."
echo "======================================"

# Configure with CMake for CUDA
cmake -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_CXX_STANDARD=17 \
      -DKokkos_ENABLE_CUDA=ON \
      -DKokkos_ARCH_TURING75=ON \
      -DKokkos_ENABLE_CUDA_LAMBDA=ON \
      -DKokkos_ENABLE_SERIAL=ON \
      ..

if [ $? -eq 0 ]; then
    echo ""
    echo "✓ Configuration successful!"
    echo ""
    echo "Building project..."
    echo "=================="
    
    # Build the project
    make -j$(nproc)
    
    if [ $? -eq 0 ]; then
        echo ""
        echo "✅ Build completed successfully!"
        echo ""
        echo "Available executables:"
        echo "  ./matrix_mult_demo           - Basic comparison demo"
        echo "  ./comprehensive_comparison   - Full OpenMP vs Kokkos vs CUDA comparison"
        echo ""
        echo "To run CUDA demos:"
        echo "  ./matrix_mult_demo"
        echo "  ./comprehensive_comparison"
        echo ""
        echo "Expected performance on RTX 2060:"
        echo "  - Serial: ~1-2 GFLOPS"
        echo "  - OpenMP: ~4-8 GFLOPS (depending on CPU)"
        echo "  - CUDA: ~50-200+ GFLOPS (matrix multiplication)"
    else
        echo "❌ Build failed!"
        exit 1
    fi
else
    echo "❌ Configuration failed!"
    echo ""
    echo "Common issues and solutions:"
    echo "1. CUDA not found:"
    echo "   - Install CUDA Toolkit"
    echo "   - Add CUDA to PATH: export PATH=/usr/local/cuda/bin:\$PATH"
    echo ""
    echo "2. Compute capability mismatch:"
    echo "   - RTX 2060 uses Turing architecture (7.5)"
    echo "   - Modify -DKokkos_ARCH_TURING75=ON if needed"
    echo ""
    echo "3. Compiler compatibility:"
    echo "   - Ensure GCC 7+ or compatible compiler"
    echo "   - Check CUDA compiler compatibility"
    exit 1
fi
