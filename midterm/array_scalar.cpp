#include <iostream>
#include <omp.h>

using namespace std;

void scaleArray(int* arr, int n, int scalar) {
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        arr[i] *= scalar;
    }
}

int main(int argc, char** argv) {

    int p = atoi(argv[1]);    
    omp_set_num_threads(p);

    int n = 10000;
    int arr[n];
    int scalar = 3;

    for (int i = 0; i < n; i++)
        arr[i] = i + 1;

    double time = -omp_get_wtime();
    scaleArray(arr, n, scalar);
    time = omp_get_wtime();

    cout << "Execution Time: " << time << " s" << endl;

    // for (int i = 0; i < n; i++)
    //     cout << arr[i] << ", ";

    return 0;
}
