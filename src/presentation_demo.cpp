#include <Kokkos_Core.hpp>
#include <chrono>
#include <iostream>
#include <iomanip>

// 🎯 PRESENTATION DEMO: Same Code, Different Performance
// This single kernel runs on ANY hardware with optimal performance

template<class ExecutionSpace>
struct PerformancePortabilityDemo {
    using memory_space = typename ExecutionSpace::memory_space;
    using matrix_type = Kokkos::View<double**, memory_space>;
    
    matrix_type A, B, C;
    int N;
    
    PerformancePortabilityDemo(int size) : N(size) {
        // Allocate matrices - memory automatically placed optimally!
        A = matrix_type("A", N, N);
        B = matrix_type("B", N, N);
        C = matrix_type("C", N, N);
        
        // Initialize with simple pattern
        Kokkos::parallel_for("init", Kokkos::RangePolicy<ExecutionSpace>(0, N),
            KOKKOS_LAMBDA(int i) {
                for(int j = 0; j < N; j++) {
                    A(i,j) = i + j;
                    B(i,j) = i * j;
                    C(i,j) = 0.0;
                }
            });
    }
    
    double run_benchmark() {
        // 🚀 THE SAME CODE that runs on CPU, GPU, anywhere!
        auto start = std::chrono::high_resolution_clock::now();
        
        Kokkos::parallel_for("matrix_multiply", 
            Kokkos::RangePolicy<ExecutionSpace>(0, N),
            KOKKOS_LAMBDA(int i) {
                for(int j = 0; j < N; j++) {
                    double sum = 0.0;
                    for(int k = 0; k < N; k++) {
                        sum += A(i,k) * B(k,j);
                    }
                    C(i,j) = sum;
                }
            });
        
        Kokkos::fence(); // Wait for completion
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        return duration.count() / 1000.0; // milliseconds
    }
};

template<class ExecutionSpace>
void demonstrate_execution_space(const std::string& name, int matrix_size) {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "🎯 EXECUTION SPACE: " << name << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    PerformancePortabilityDemo<ExecutionSpace> demo(matrix_size);
    
    // Warm up
    demo.run_benchmark();
    
    // Actual benchmark
    double time_ms = demo.run_benchmark();
    double gflops = (2.0 * matrix_size * matrix_size * matrix_size) / (time_ms * 1e6);
    
    std::cout << "Matrix Size: " << matrix_size << "x" << matrix_size << std::endl;
    std::cout << "Time: " << std::fixed << std::setprecision(3) << time_ms << " ms" << std::endl;
    std::cout << "Performance: " << std::fixed << std::setprecision(1) << gflops << " GFLOPS" << std::endl;
    
    // Calculate theoretical speedup
    static double baseline_time = 0;
    if(baseline_time == 0) baseline_time = time_ms;
    
    double speedup = baseline_time / time_ms;
    std::cout << "Speedup vs baseline: " << std::fixed << std::setprecision(1) << speedup << "x" << std::endl;
}

int main(int argc, char* argv[]) {
    Kokkos::initialize(argc, argv);
    
    std::cout << "\n";
    std::cout << "🎯 KOKKOS PERFORMANCE PORTABILITY DEMONSTRATION" << std::endl;
    std::cout << "===============================================" << std::endl;
    std::cout << "SAME CODE → DIFFERENT HARDWARE → OPTIMAL PERFORMANCE" << std::endl;
    std::cout << "\nKokkos Configuration:" << std::endl;
    Kokkos::print_configuration(std::cout);
    
    const int matrix_size = 1024;
    
    std::cout << "\n\n📊 PERFORMANCE RESULTS:" << std::endl;
    std::cout << "The IDENTICAL kernel code running on different execution spaces:\n" << std::endl;
    
    // 🎯 SAME CODE, DIFFERENT PERFORMANCE!
    
    #ifdef KOKKOS_ENABLE_SERIAL
    demonstrate_execution_space<Kokkos::Serial>("CPU Serial (Baseline)", matrix_size);
    #endif
    
    #ifdef KOKKOS_ENABLE_OPENMP
    demonstrate_execution_space<Kokkos::OpenMP>("CPU OpenMP (Multi-core)", matrix_size);
    #endif
    
    #ifdef KOKKOS_ENABLE_CUDA
    demonstrate_execution_space<Kokkos::Cuda>("GPU CUDA (Massively Parallel)", matrix_size);
    #endif
    
    #ifdef KOKKOS_ENABLE_HIP
    demonstrate_execution_space<Kokkos::HIP>("GPU HIP/ROCm (AMD)", matrix_size);
    #endif
    
    #ifdef KOKKOS_ENABLE_SYCL
    demonstrate_execution_space<Kokkos::SYCL>("GPU SYCL (Intel)", matrix_size);
    #endif
    
    std::cout << "\n\n🎯 KEY TAKEAWAYS FOR YOUR PRESENTATION:" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "✅ SAME SOURCE CODE runs on all hardware" << std::endl;
    std::cout << "✅ AUTOMATIC OPTIMIZATION for each platform" << std::endl;
    std::cout << "✅ NO SEPARATE KERNELS needed for GPU" << std::endl;
    std::cout << "✅ FUTURE-PROOF code for new architectures" << std::endl;
    std::cout << "✅ DEVELOPMENT PRODUCTIVITY gains" << std::endl;
    std::cout << "✅ MAINTENANCE reduced to single codebase" << std::endl;
    
    std::cout << "\n🚀 PERFORMANCE PORTABILITY = WRITE ONCE, RUN FAST EVERYWHERE!" << std::endl;
    
    Kokkos::finalize();
    return 0;
}
