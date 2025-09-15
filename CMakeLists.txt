cmake_minimum_required(VERSION 3.16)
project(KokkosMatrixMultDemo CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find or build Kokkos
find_package(Kokkos QUIET)

if(NOT Kokkos_FOUND)
    message(STATUS "Kokkos not found, downloading and building...")
    
    include(FetchContent)
    FetchContent_Declare(
        kokkos
        GIT_REPOSITORY https://github.com/kokkos/kokkos.git
        GIT_TAG        4.3.01
    )
    
    # Configure Kokkos options
    set(Kokkos_ENABLE_SERIAL ON CACHE BOOL "")
    
    # Force enable OpenMP with homebrew libomp
    if(APPLE AND EXISTS "/opt/homebrew/opt/libomp")
        set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp -I/opt/homebrew/opt/libomp/include" CACHE STRING "")
        set(OpenMP_CXX_LIB_NAMES "omp" CACHE STRING "")
        set(OpenMP_omp_LIBRARY "/opt/homebrew/opt/libomp/lib/libomp.dylib" CACHE PATH "")
        set(Kokkos_ENABLE_OPENMP ON CACHE BOOL "")
        message(STATUS "Forcing OpenMP with homebrew libomp")
    else()
        # Try to enable OpenMP if available
        find_package(OpenMP QUIET)
        if(OpenMP_CXX_FOUND)
            set(Kokkos_ENABLE_OPENMP ON CACHE BOOL "")
            message(STATUS "OpenMP found, enabling Kokkos OpenMP backend")
        else()
            set(Kokkos_ENABLE_OPENMP OFF CACHE BOOL "")
            message(STATUS "OpenMP not found, disabling Kokkos OpenMP backend")
        endif()
    endif()
    
    # Enable CUDA if available
    include(CheckLanguage)
    check_language(CUDA)
    if(CMAKE_CUDA_COMPILER)
        enable_language(CUDA)
        set(Kokkos_ENABLE_CUDA ON CACHE BOOL "")
        # Set CUDA architecture for RTX 2060 (Turing - Compute Capability 7.5)
        set(Kokkos_ARCH_TURING75 ON CACHE BOOL "")
        message(STATUS "CUDA found, enabling Kokkos CUDA backend for Turing architecture")
    else()
        set(Kokkos_ENABLE_CUDA OFF CACHE BOOL "")
        message(STATUS "CUDA not found, disabling Kokkos CUDA backend")
    endif()
    
    FetchContent_MakeAvailable(kokkos)
endif()

# Create executables
add_executable(matrix_mult_demo src/matrix_mult_demo.cpp)
add_executable(comprehensive_comparison src/comprehensive_comparison.cpp)
add_executable(presentation_demo src/presentation_demo.cpp)

# Link with Kokkos
target_link_libraries(matrix_mult_demo Kokkos::kokkos)
target_link_libraries(comprehensive_comparison Kokkos::kokkos)
target_link_libraries(presentation_demo Kokkos::kokkos)

# Link Kokkos
target_link_libraries(matrix_mult_demo Kokkos::kokkos)
target_link_libraries(comprehensive_comparison Kokkos::kokkos)

# Link OpenMP if on macOS with homebrew
if(APPLE AND EXISTS "/opt/homebrew/opt/libomp")
    target_link_libraries(matrix_mult_demo "/opt/homebrew/opt/libomp/lib/libomp.dylib")
    target_link_libraries(comprehensive_comparison "/opt/homebrew/opt/libomp/lib/libomp.dylib")
    # Enable OpenMP compilation for traditional OpenMP code
    target_compile_options(comprehensive_comparison PRIVATE "-Xpreprocessor" "-fopenmp")
    target_compile_definitions(comprehensive_comparison PRIVATE "_OPENMP")
endif()

# Set compile features
target_compile_features(matrix_mult_demo PRIVATE cxx_std_17)
target_compile_features(comprehensive_comparison PRIVATE cxx_std_17)

# Add optimization flags
if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    target_compile_options(matrix_mult_demo PRIVATE -O3)
endif()
