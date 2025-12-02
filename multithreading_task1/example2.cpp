#include <iostream>
#include <fstream>
#include <thread>
#include <vector>
#include <omp.h>

using namespace std;

size_t accumulator(size_t start, size_t end) {
    size_t partial = 0;
    for (size_t i = start; i < end; i++) {
        partial += i;
    }
    return partial;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        cout << "Usage: " << argv[0] << " n p_max" << endl;
        return 1;
    }

    size_t n = atoi(argv[1]);
    size_t p_max = atoi(argv[2]);

    ofstream fout("benchmark.txt");
    fout << "threads,parallel_time,sequential_time" << endl;

    for (size_t p = 1; p <= p_max; p *= 2) {
        vector<thread> threads;
        vector<size_t> results(p, 0);

        double parallel_time = -omp_get_wtime();
        size_t chunk = (n + p - 1) / p;

        for (size_t id = 0; id < p; id++) {
            size_t start = id * chunk;
            size_t end = min(start + chunk, n + 1);
            threads.emplace_back([&, id, start, end]() {
                results[id] = accumulator(start, end);
            });
        }

        for (auto& t : threads) t.join();
        size_t total_sum = 0;
        for (auto r : results) total_sum += r;
        parallel_time += omp_get_wtime();

        double sequential_time = -omp_get_wtime();
        size_t seq_sum = 0;
        for (size_t i = 0; i <= n; i++) seq_sum += i;
        sequential_time += omp_get_wtime();

        fout << p << "," << parallel_time << "," << sequential_time << endl;
    }

    fout.close();
    return 0;
}