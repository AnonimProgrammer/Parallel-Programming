#include <iostream>
#include <omp.h>
#include <vector>

using namespace std;

int main(int argc, char** argv) {

    size_t p = atoi(argv[1]);

    int n = 100; int m = 100;
    int result[n][m] = {};
    int matrix1[n][m] = {};
    int matrix2[n][m] = {};

    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < m; j++) {
            matrix1[i][j] = i;
            matrix2[i][j] = i;
        }
    }

    // double serial_time = -omp_get_wtime();
    // for (size_t i = 0; i < n; i++) {
    //     for (size_t j = 0; j < m; j++) {
    //         result[i][j] = matrix1[i][j] + matrix2[i][j];
    //     }
    // }   
    // serial_time = omp_get_wtime();
    // cout << "Serial Execution Time: " << serial_time << "s" << endl;


    omp_set_num_threads(p);
    double parallel_time = -omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < m; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
    parallel_time = omp_get_wtime();
    cout << "Parallel Execution Time: " << parallel_time << "s" << endl;
    
    return 0;
}