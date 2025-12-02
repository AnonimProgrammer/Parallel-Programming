#include <omp.h>
#include <iostream>
using namespace std;

void simple(int n, float *a, float *b) {
    int i;
    #pragma omp parallel for shared(a, b, n) private(i)
    for (i = 1; i < n; i++) {
        b[i] = (a[i] + a[i - 1]) / 2.0;
    }
}

int main() {
    int n = 5;
    float a[] = {1, 2, 3, 4, 5};
    float b[5] = {};

    simple(n, a, b);

    cout << "Result: ";
    for (int i = 0; i < n; i++) cout << b[i] << " ";
    cout << endl;
}
