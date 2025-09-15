#include <iostream>
#include <chrono>
#include <cstdlib>
using namespace std;

void init_matrix(double* A, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i*n + j] = (rand() % 5) / 5.0;
}

int main() {
    srand(0); // reproducible
    for (int n = 200; n <= 1000; n += 200) {
        double* A = new double[n*n];
        double* B = new double[n*n];
        double* C = new double[n*n]();

        init_matrix(A, n);
        init_matrix(B, n);

        auto start = chrono::steady_clock::now();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                double acc = 0.0;
                for (int k = 0; k < n; k++)
                    acc += A[i*n+k] * B[k*n+j];
                C[i*n+j] = acc;
            }
        auto end = chrono::steady_clock::now();

        cout << "n=" << n << " tiempo: "
             << chrono::duration<double>(end-start).count() << " s\n";

        delete[] A; delete[] B; delete[] C;
    }
}
