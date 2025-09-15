#include <iostream>
#include <array>
#include <chrono>
using namespace std;

constexpr int N = 2000;

int main() {
    static array<array<double, N>, N> M{};
    static array<double, N> v{}, res{};

    // Inicialización
    for (int i = 0; i < N; i++) {
        v[i] = 1.0;
        for (int j = 0; j < N; j++) {
            M[i][j] = 1.0;
        }
    }

    // Caso 1: fila interna
    fill(res.begin(), res.end(), 0.0);
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            res[i] += M[i][j] * v[j];
    auto t2 = chrono::steady_clock::now();
    cout << "Tiempo bucle fila: " 
         << chrono::duration<double>(t2 - t1).count() << " s\n";

    // Caso 2: columna interna
    fill(res.begin(), res.end(), 0.0);
    auto t3 = chrono::steady_clock::now();
    for (int j = 0; j < N; j++)
        for (int i = 0; i < N; i++)
            res[i] += M[i][j] * v[j];
    auto t4 = chrono::steady_clock::now();
    cout << "Tiempo bucle columna: "
         << chrono::duration<double>(t4 - t3).count() << " s\n";
}
