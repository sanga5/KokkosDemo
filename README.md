# Kokkos Matrix Multiplication Demo

This project demonstrates the performance benefits of using Kokkos for parallel matrix multiplication on different execution spaces (Serial, OpenMP, CUDA).

## 🏠 **Running on Desktop with RTX 2060**

### Prerequisites for Desktop/Gaming PC:

#### **1. NVIDIA RTX 2060 Setup:**
- **GPU**: RTX 2060 (Turing architecture, Compute Capability 7.5)
- **CUDA Toolkit**: Version 11.0 or later
- **NVIDIA Drivers**: Latest GeForce drivers

#### **2. Software Requirements:**

**Linux:**
```bash
# Install CUDA Toolkit (Ubuntu/Debian)
wget https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2204/x86_64/cuda-ubuntu2204.pin
sudo mv cuda-ubuntu2204.pin /etc/apt/preferences.d/cuda-repository-pin-600
sudo apt-get update
sudo apt-get -y install cuda-toolkit

# Install build tools
sudo apt-get install build-essential cmake git
```

**Windows:**
- Download and install [CUDA Toolkit](https://developer.nvidia.com/cuda-downloads)
- Install [Visual Studio 2019+](https://visualstudio.microsoft.com/) with C++ support
- Install [CMake](https://cmake.org/download/)
- Install [Git](https://git-scm.com/download/win)

## 🚀 **Building for CUDA (RTX 2060)**

### **Linux/macOS:**
```bash
# Make the CUDA build script executable
chmod +x build_cuda.sh

# Run the CUDA build
./build_cuda.sh
```

### **Windows:**
```batch
# Run the Windows CUDA build script
build_cuda.bat
```

### **Manual Build (All Platforms):**
```bash
mkdir build && cd build

# Configure with CUDA support for RTX 2060
cmake -DCMAKE_BUILD_TYPE=Release \
      -DKokkos_ENABLE_CUDA=ON \
      -DKokkos_ARCH_TURING75=ON \
      -DKokkos_ENABLE_CUDA_LAMBDA=ON \
      -DKokkos_ENABLE_SERIAL=ON \
      ..

# Build
make -j$(nproc)  # Linux/macOS
# or
cmake --build . --config Release --parallel  # Windows
```

## 🎮 **Expected Performance on RTX 2060**

### **Performance Benchmarks:**
- **Serial CPU**: ~1-2 GFLOPS
- **OpenMP CPU**: ~4-8 GFLOPS (depends on your CPU cores)
- **CUDA GPU**: **~50-200+ GFLOPS** 🔥

### **Speedup Expectations:**
- **CUDA vs Serial**: **25-100x faster**
- **CUDA vs OpenMP**: **10-25x faster**

## 🏃 **Running the Demos**

### **Basic Demo:**
```bash
./matrix_mult_demo
```

### **Comprehensive Comparison:**
```bash
./comprehensive_comparison
```

### **Windows (from build directory):**
```batch
Release\matrix_mult_demo.exe
Release\comprehensive_comparison.exe
```

## 📊 **Sample Output on RTX 2060**

```
Comprehensive Performance Comparison
Traditional C++, OpenMP vs Kokkos
=====================================

Matrix Size: 1024x1024
   Traditional C++      1024x1024       1500.000 ms          1.43 GFLOPS
Traditional OpenMP      1024x1024        300.000 ms          7.16 GFLOPS
                                                                      5.00x
     Kokkos Serial      1024x1024       1450.000 ms          1.48 GFLOPS
                                                                      1.03x
     Kokkos OpenMP      1024x1024        280.000 ms          7.67 GFLOPS
                                                                      5.36x
     Kokkos CUDA        1024x1024         15.000 ms        143.17 GFLOPS
                                                                    100.00x
```

## 🔧 **Troubleshooting**

### **CUDA Not Found:**
```bash
# Add CUDA to PATH (Linux)
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH

# Windows - Add to system PATH:
C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.x\bin
```

### **Architecture Mismatch:**
If you have a different GPU, modify the architecture:
- RTX 3060/3070/3080/3090: `-DKokkos_ARCH_AMPERE80=ON`
- RTX 4060/4070/4080/4090: `-DKokkos_ARCH_ADA89=ON`
- GTX 1060/1070/1080: `-DKokkos_ARCH_PASCAL61=ON`

### **Memory Issues:**
For large matrices on RTX 2060 (6GB VRAM):
- Start with smaller matrix sizes (512x512, 1024x1024)
- Monitor GPU memory usage with `nvidia-smi`

## 🎯 **Key Performance Benefits**

1. **Performance Portability**: Same code runs on CPU and GPU
2. **Massive Parallelism**: RTX 2060 has 1920 CUDA cores
3. **Memory Bandwidth**: ~336 GB/s memory bandwidth vs ~50 GB/s on CPU
4. **Single Source Code**: No separate CUDA kernels needed

## Prerequisites (Original)

- CMake (3.16 or later)
- C++17 compatible compiler
- Optional: CUDA toolkit (for GPU execution)
- Optional: OpenMP (for CPU parallelization)

## Building Kokkos

This project will automatically download and build Kokkos as part of the build process.

## Building the Demo

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```

## Running the Demo

```bash
./matrix_mult_demo
```

The demo will run matrix multiplication with different matrix sizes and compare:
- Serial execution
- OpenMP parallel execution (if available)
- CUDA parallel execution (if available)

## Performance Results

The program will output timing comparisons and speedup factors for each execution space.

## Project Structure

- `src/matrix_mult_demo.cpp` - Main demo application
- `CMakeLists.txt` - Build configuration
- `README.md` - This file
