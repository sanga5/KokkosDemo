#include <Kokkos_Core.hpp>
#include <chrono>
#include <iostream>
#include <random>
#include <iomanip>
#include <vector>
#include <string>

#ifdef _OPENMP
#include <omp.h>
#endif

// Traditional C++ matrix multiplication (no parallelization)
void traditional_matrix_mult(const std::vector<std::vector<double>>& A,
                             const std::vector<std::vector<double>>& B,
                             std::vector<std::vector<double>>& C,
                             int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

// Traditional OpenMP matrix multiplication
void openmp_matrix_mult(const std::vector<std::vector<double>>& A,
                        const std::vector<std::vector<double>>& B,
                        std::vector<std::vector<double>>& C,
                        int N) {
#ifdef _OPENMP
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
#else
    // Fallback to traditional if OpenMP not available
    traditional_matrix_mult(A, B, C, N);
#endif
}

// Kokkos matrix multiplication kernel
template<class ExecutionSpace>
struct MatrixMultiply {
    using matrix_type = Kokkos::View<double**, ExecutionSpace>;
    
    matrix_type A, B, C;
    int N;
    
    MatrixMultiply(matrix_type A_, matrix_type B_, matrix_type C_, int N_)
        : A(A_), B(B_), C(C_), N(N_) {}
    
    KOKKOS_INLINE_FUNCTION
    void operator()(const int i) const {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += A(i, k) * B(k, j);
            }
            C(i, j) = sum;
        }
    }
};

// Performance timing utility
class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    
public:
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
    }
    
    double stop() {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            end_time - start_time);
        return duration.count() / 1000.0; // Return milliseconds
    }
};

// Initialize matrix with random values
template<class ExecutionSpace>
void initialize_matrix(Kokkos::View<double**, ExecutionSpace>& matrix, int N) {
    auto h_matrix = Kokkos::create_mirror_view(matrix);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            h_matrix(i, j) = dis(gen);
        }
    }
    
    Kokkos::deep_copy(matrix, h_matrix);
}

// Run traditional matrix multiplication benchmark
double run_traditional_matrix_mult(int N) {
    // Allocate matrices using std::vector
    std::vector<std::vector<double>> A(N, std::vector<double>(N));
    std::vector<std::vector<double>> B(N, std::vector<double>(N));
    std::vector<std::vector<double>> C(N, std::vector<double>(N));
    
    // Initialize matrices with random values
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            A[i][j] = dis(gen);
            B[i][j] = dis(gen);
        }
    }
    
    // Warm up
    traditional_matrix_mult(A, B, C, N);
    
    // Time the computation
    Timer timer;
    timer.start();
    
    traditional_matrix_mult(A, B, C, N);
    
    double time_ms = timer.stop();
    
    std::cout << std::setw(18) << "Traditional C++" 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
    
    return time_ms;
}

// Run traditional OpenMP matrix multiplication benchmark
double run_openmp_matrix_mult(int N) {
    // Allocate matrices using std::vector
    std::vector<std::vector<double>> A(N, std::vector<double>(N));
    std::vector<std::vector<double>> B(N, std::vector<double>(N));
    std::vector<std::vector<double>> C(N, std::vector<double>(N));
    
    // Initialize matrices with random values
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            A[i][j] = dis(gen);
            B[i][j] = dis(gen);
        }
    }
    
    // Warm up
    openmp_matrix_mult(A, B, C, N);
    
    // Time the computation
    Timer timer;
    timer.start();
    
    openmp_matrix_mult(A, B, C, N);
    
    double time_ms = timer.stop();
    
#ifdef _OPENMP
    std::cout << std::setw(18) << "Traditional OpenMP" 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
#else
    std::cout << std::setw(18) << "OpenMP (disabled)" 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
#endif
    
    return time_ms;
}

// Run Kokkos matrix multiplication benchmark
template<class ExecutionSpace>
double run_kokkos_matrix_mult(int N, const std::string& exec_space_name) {
    using matrix_type = Kokkos::View<double**, ExecutionSpace>;
    
    // Allocate matrices
    matrix_type A("A", N, N);
    matrix_type B("B", N, N);
    matrix_type C("C", N, N);
    
    // Initialize matrices
    initialize_matrix(A, N);
    initialize_matrix(B, N);
    
    // Create kernel
    MatrixMultiply<ExecutionSpace> kernel(A, B, C, N);
    
    // Warm up
    Kokkos::parallel_for("warmup", Kokkos::RangePolicy<ExecutionSpace>(0, N), kernel);
    Kokkos::fence();
    
    // Time the computation
    Timer timer;
    timer.start();
    
    Kokkos::parallel_for("matrix_mult", Kokkos::RangePolicy<ExecutionSpace>(0, N), kernel);
    Kokkos::fence();
    
    double time_ms = timer.stop();
    
    std::cout << std::setw(18) << exec_space_name 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
    
    return time_ms;
}

int main(int argc, char* argv[]) {
    Kokkos::initialize(argc, argv);
    
    std::cout << "Comprehensive Performance Comparison\n";
    std::cout << "Traditional C++, OpenMP vs Kokkos\n";
    std::cout << "=====================================\n\n";
    
    // Print Kokkos configuration
    std::cout << "Kokkos Configuration:\n";
    Kokkos::print_configuration(std::cout);
    std::cout << "\n";
    
#ifdef _OPENMP
    std::cout << "OpenMP is available with " << omp_get_max_threads() << " threads\n\n";
#else
    std::cout << "OpenMP is NOT available\n\n";
#endif
    
    // Test different matrix sizes
    std::vector<int> sizes = {512, 1024};
    
    std::cout << std::setw(18) << "Implementation" 
              << std::setw(15) << "Matrix Size"
              << std::setw(15) << "Time"
              << std::setw(15) << "Performance" 
              << std::setw(15) << "Speedup" << std::endl;
    std::cout << std::string(78, '-') << std::endl;
    
    for (int N : sizes) {
        std::cout << "\nMatrix Size: " << N << "x" << N << std::endl;
        
        // Traditional C++ execution (baseline)
        double traditional_time = run_traditional_matrix_mult(N);
        
        // Traditional OpenMP execution
        double openmp_time = run_openmp_matrix_mult(N);
        double openmp_speedup = traditional_time / openmp_time;
        std::cout << std::setw(18) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << openmp_speedup << "x" << std::endl;
        
        // Kokkos Serial execution
        #ifdef KOKKOS_ENABLE_SERIAL
        double kokkos_serial_time = run_kokkos_matrix_mult<Kokkos::Serial>(N, "Kokkos Serial");
        double kokkos_serial_speedup = traditional_time / kokkos_serial_time;
        std::cout << std::setw(18) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << kokkos_serial_speedup << "x" << std::endl;
        #endif
        
        // Kokkos OpenMP execution
        #ifdef KOKKOS_ENABLE_OPENMP
        double kokkos_openmp_time = run_kokkos_matrix_mult<Kokkos::OpenMP>(N, "Kokkos OpenMP");
        double kokkos_openmp_speedup = traditional_time / kokkos_openmp_time;
        std::cout << std::setw(18) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << kokkos_openmp_speedup << "x" << std::endl;
        
        // Show Kokkos vs Traditional OpenMP comparison
        double kokkos_vs_openmp = openmp_time / kokkos_openmp_time;
        std::cout << std::setw(18) << "(vs Trad. OpenMP)"
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << kokkos_vs_openmp << "x" << std::endl;
        #endif
        
        // Kokkos CUDA execution
        #ifdef KOKKOS_ENABLE_CUDA
        double kokkos_cuda_time = run_kokkos_matrix_mult<Kokkos::Cuda>(N, "Kokkos CUDA");
        double kokkos_cuda_speedup = traditional_time / kokkos_cuda_time;
        std::cout << std::setw(18) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << kokkos_cuda_speedup << "x" << std::endl;
        
        // Show CUDA vs OpenMP comparison
        #ifdef KOKKOS_ENABLE_OPENMP
        double cuda_vs_openmp = kokkos_openmp_time / kokkos_cuda_time;
        std::cout << std::setw(18) << "(vs Kokkos OpenMP)"
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << cuda_vs_openmp << "x" << std::endl;
        #endif
        #endif
        
        std::cout << std::endl;
    }
    
    std::cout << "\nKey Advantages of Kokkos over Traditional OpenMP:\n";
    std::cout << "================================================\n";
    std::cout << "1. Performance Portability: Same code runs on CPU/GPU\n";
    std::cout << "2. Memory Management: Automatic layout optimization\n";
    std::cout << "3. Better Vectorization: Architecture-specific optimizations\n";
    std::cout << "4. Single Source: No need for separate GPU kernels\n";
    std::cout << "5. Advanced Patterns: Reductions, scans, team policies\n";
    std::cout << "6. Memory Safety: Bounds checking in debug mode\n";
    std::cout << "7. Maintainability: One codebase for all platforms\n\n";
    
    Kokkos::finalize();
    return 0;
}
