#include <Kokkos_Core.hpp>
#include <chrono>
#include <iostream>
#include <random>
#include <iomanip>
#include <vector>

// Traditional C++ matrix multiplication (no Kokkos)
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

// Matrix multiplication kernel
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

// Verify results
template<class ExecutionSpace>
bool verify_result(const Kokkos::View<double**, ExecutionSpace>& C1,
                   const Kokkos::View<double**, ExecutionSpace>& C2,
                   int N, double tolerance = 1e-10) {
    auto h_C1 = Kokkos::create_mirror_view(C1);
    auto h_C2 = Kokkos::create_mirror_view(C2);
    
    Kokkos::deep_copy(h_C1, C1);
    Kokkos::deep_copy(h_C2, C2);
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (std::abs(h_C1(i, j) - h_C2(i, j)) > tolerance) {
                return false;
            }
        }
    }
    return true;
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
    
    std::cout << std::setw(15) << "Traditional C++" 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
    
    return time_ms;
}

// Run matrix multiplication benchmark
template<class ExecutionSpace>
double run_matrix_mult(int N, const std::string& exec_space_name) {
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
    
    std::cout << std::setw(15) << exec_space_name 
              << std::setw(10) << N << "x" << N
              << std::setw(15) << std::fixed << std::setprecision(3) << time_ms << " ms"
              << std::setw(15) << std::fixed << std::setprecision(3) 
              << (2.0 * N * N * N) / (time_ms * 1e6) << " GFLOPS" << std::endl;
    
    return time_ms;
}

int main(int argc, char* argv[]) {
    Kokkos::initialize(argc, argv);
    
    std::cout << "Matrix Multiplication Performance Comparison\n";
    std::cout << "Traditional C++ vs Kokkos Serial\n";
    std::cout << "==========================================\n\n";
    
    // Print Kokkos configuration
    std::cout << "Kokkos Configuration:\n";
    Kokkos::print_configuration(std::cout);
    std::cout << "\n";
    
    // Test different matrix sizes
    std::vector<int> sizes = {256, 512, 1024};
    
    std::cout << std::setw(15) << "Implementation" 
              << std::setw(15) << "Matrix Size"
              << std::setw(15) << "Time"
              << std::setw(15) << "Performance" 
              << std::setw(15) << "Speedup" << std::endl;
    std::cout << std::string(75, '-') << std::endl;
    
    for (int N : sizes) {
        std::cout << "\nMatrix Size: " << N << "x" << N << std::endl;
        
        // Traditional C++ execution
        double traditional_time = run_traditional_matrix_mult(N);
        
        // Kokkos Serial execution
        #ifdef KOKKOS_ENABLE_SERIAL
        double kokkos_time = run_matrix_mult<Kokkos::Serial>(N, "Kokkos Serial");
        double speedup = traditional_time / kokkos_time;
        std::cout << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << speedup << "x" << std::endl;
        #endif
        
        // OpenMP execution if available
        #ifdef KOKKOS_ENABLE_OPENMP
        double openmp_time = run_matrix_mult<Kokkos::OpenMP>(N, "Kokkos OpenMP");
        double openmp_speedup = traditional_time / openmp_time;
        std::cout << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << openmp_speedup << "x" << std::endl;
        #endif
        
        // CUDA execution if available
        #ifdef KOKKOS_ENABLE_CUDA
        double cuda_time = run_matrix_mult<Kokkos::Cuda>(N, "Kokkos CUDA");
        double cuda_speedup = traditional_time / cuda_time;
        std::cout << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << ""
                  << std::setw(15) << std::fixed << std::setprecision(2) 
                  << cuda_speedup << "x" << std::endl;
        #endif
        
        std::cout << std::endl;
    }
    
    std::cout << "\nComparison completed!\n";
    std::cout << "Traditional C++ vs Kokkos implementations show performance differences.\n";
    std::cout << "Speedup values show how much faster Kokkos is compared to traditional C++.\n";
    
    Kokkos::finalize();
    return 0;
}
