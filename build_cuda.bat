@echo off
REM Kokkos CUDA Build Script for Windows with RTX 2060
REM This script configures and builds Kokkos with CUDA support on Windows

echo Kokkos CUDA Build Setup for RTX 2060 (Windows)
echo ================================================

REM Check if CUDA is available
where nvcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ❌ CUDA compiler not found!
    echo Please install CUDA Toolkit from: https://developer.nvidia.com/cuda-downloads
    echo Make sure CUDA bin directory is in your PATH
    pause
    exit /b 1
)

echo ✓ CUDA compiler found
nvcc --version | findstr "release"

REM Check if NVIDIA driver supports CUDA
where nvidia-smi >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ❌ NVIDIA driver not found!
    echo Please install NVIDIA drivers
    pause
    exit /b 1
)

echo ✓ NVIDIA driver found
nvidia-smi --query-gpu=name,driver_version,cuda_version --format=csv,noheader,nounits

REM Create build directory
if not exist "build" mkdir build
cd build

REM Clean previous build if it exists
if exist "CMakeCache.txt" (
    echo Cleaning previous build...
    del /q *.*
    for /d %%i in (*) do rmdir /s /q "%%i"
)

echo.
echo Configuring build with CUDA support...
echo ======================================

REM Configure with CMake for CUDA (Visual Studio)
cmake -G "Visual Studio 16 2019" -A x64 ^
      -DCMAKE_BUILD_TYPE=Release ^
      -DCMAKE_CXX_STANDARD=17 ^
      -DKokkos_ENABLE_CUDA=ON ^
      -DKokkos_ARCH_TURING75=ON ^
      -DKokkos_ENABLE_CUDA_LAMBDA=ON ^
      -DKokkos_ENABLE_SERIAL=ON ^
      ..

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ✓ Configuration successful!
    echo.
    echo Building project...
    echo ==================
    
    REM Build the project
    cmake --build . --config Release --parallel
    
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo ✅ Build completed successfully!
        echo.
        echo Available executables in build\Release\:
        echo   matrix_mult_demo.exe           - Basic comparison demo
        echo   comprehensive_comparison.exe   - Full OpenMP vs Kokkos vs CUDA comparison
        echo.
        echo To run CUDA demos:
        echo   Release\matrix_mult_demo.exe
        echo   Release\comprehensive_comparison.exe
        echo.
        echo Expected performance on RTX 2060:
        echo   - Serial: ~1-2 GFLOPS
        echo   - OpenMP: ~4-8 GFLOPS (depending on CPU)
        echo   - CUDA: ~50-200+ GFLOPS (matrix multiplication)
    ) else (
        echo ❌ Build failed!
        pause
        exit /b 1
    )
) else (
    echo ❌ Configuration failed!
    echo.
    echo Common issues and solutions:
    echo 1. Visual Studio not found:
    echo    - Install Visual Studio 2019 or later with C++ support
    echo    - Or use different generator: cmake -G "MinGW Makefiles" ...
    echo.
    echo 2. CUDA not found:
    echo    - Install CUDA Toolkit
    echo    - Add CUDA to PATH: set PATH=C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v11.x\bin;%%PATH%%
    echo.
    echo 3. Compute capability mismatch:
    echo    - RTX 2060 uses Turing architecture (7.5)
    echo    - Modify -DKokkos_ARCH_TURING75=ON if needed
    pause
    exit /b 1
)

pause
