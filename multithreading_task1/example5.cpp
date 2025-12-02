#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <omp.h>
#include <chrono> 

size_t blocksearch(size_t start, size_t end, int* data, int value) {
    size_t count = 0;
    for (size_t i = start; i < end; i++) {
        if (data[i] == value) count++;
    }
    return count;
}

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <n> <p> <value>" << std::endl;
        return 1;
    }

    size_t n = atoi(argv[1]);
    size_t p = atoi(argv[2]);
    int value = atoi(argv[3]);

    std::default_random_engine engine(5);
    std::uniform_int_distribution<int> dist(1, 10);
    int* data = new int[n];
    for (size_t i = 0; i < n; i++) data[i] = dist(engine);

    // --- Parallel execution using OpenMP ---
    omp_set_num_threads(p);
     
    auto start_parallel = std::chrono::high_resolution_clock::now();
    size_t total = 0;

    #pragma omp parallel reduction(+:total)
    {
        size_t thread_id = omp_get_thread_num();
        size_t block_size = n / p;
        size_t start = thread_id * block_size;
        size_t end = (thread_id == p - 1) ? n : start + block_size;
        
        total += blocksearch(start, end, data, value);
    }
    
    auto end_parallel = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t_parallel = end_parallel - start_parallel;

    // --- Serial execution ---
    auto start_serial = std::chrono::high_resolution_clock::now();
    size_t serial_total = 0;
    for (size_t i = 0; i < n; i++) {
        if (data[i] == value) serial_total++;
    }
    auto end_serial = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> t_serial = end_serial - start_serial;

    std::cout << "Parallel execution time: " << t_parallel.count() << "s; Total: " << total << std::endl;
    std::cout << "Serial execution time: " << t_serial.count() << "s; Total: " << serial_total << std::endl;
    std::cout << "Speedup ratio: " << (t_serial.count() / t_parallel.count()) << "x" << std::endl;

    delete[] data;
    return 0;
}
