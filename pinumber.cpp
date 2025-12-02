#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <omp.h>

const size_t n = 1024 * 1024 * 1024;
const size_t threshold = 2024;

double f(double x) {
    return 4.0 / ( 1 + x * x );
}

double partial(size_t start, size_t end, double step) {
    double sum = 0;
    size_t block_size = end - start;

    if (block_size <= threshold) {
        for (size_t i = start; i < end; i++) {
            double x = (i + 0.5) * step;
            sum += f(x);
        }
    } else {
        double left;
        #pragma omp task shared(left)
        left = partial(start, start + block_size / 2, step);

        double right;
        #pragma omp task shared(right)
        right = partial(start + block_size / 2, end, step);

        #pragma omp taskwait
        sum = left + right;
    }
    return sum;
}

int main() {
    double h = 1.0 / n;
    double sum = 0;

    #pragma omp parallel 
    {
        #pragma omp single 
        {
            sum = partial(0, n, h);
        }
    }

    // #pragma omp parallel for reduction(+:sum)
    // for(size_t i = 0; i < n; i++) {
    //     double x = (i + 0.5) * h;
    //     sum += f(x);
    // }
    sum *= h;

    std :: cout << "PI approximation: " << sum << std :: endl;

    return 0;
}