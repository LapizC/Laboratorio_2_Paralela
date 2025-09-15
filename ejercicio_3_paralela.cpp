#include <iostream>
#include <chrono>
#include <algorithm>
#include <cstdlib>
using namespace std;

void mult_blocked(double* A, double* B, double* C, int n, int tile) {
    for (int ii = 0; ii < n; ii += tile)
        for (int jj = 0; jj < n; jj += tile)
            for (int kk = 0; kk < n; kk += tile) {
                int imax = min(ii+tile, n);
                int jmax = min(jj+tile, n);
                int kmax = min(kk+tile, n);
                for (int i = ii; i < imax; i++)
                    for (int j = jj; j < jmax; j++) {
                        double sum = C[i*n+j];
                        for (int k = kk; k < kmax; k++)
                            sum += A[i*n+k] * B[k*n+j];
                        C[i*n+j] = sum;
                    }
            }
}

int main() {
    srand(1);
    for (int n = 200; n <= 1000; n += 200) {
        double* A = new double[n*n];
        double* B = new double[n*n];
        double* C = new double[n*n]();
        for (int i = 0; i < n*n; i++) {
            A[i] = (rand() % 10) / 10.0;
            B[i] = (rand() % 10) / 10.0;
        }
        int tile = 64;
        auto t0 = chrono::steady_clock::now();
        mult_blocked(A,B,C,n,tile);
        auto t1 = chrono::steady_clock::now();
        cout << "n=" << n << " tiempo bloques: "
             << chrono::duration<double>(t1-t0).count() << " s\n";
        delete[] A; delete[] B; delete[] C;
    }
}
