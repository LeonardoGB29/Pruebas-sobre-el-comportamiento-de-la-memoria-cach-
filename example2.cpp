#include <iostream>
#include <chrono>
using namespace std;

using clk = chrono::steady_clock;
using ms  = chrono::duration<double, milli>;

const int MAX = 1000; 

int main() {
    int tam;
    cout << "Tam de las matrices ";
    cin >> tam;
    if (tam > MAX) tam = MAX;

    static double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    for (int i = 0; i < tam; ++i) {
        for (int j = 0; j < tam; ++j) {
            A[i][j] = (i % 7);
            B[i][j] = (i % 11);
            C[i][j] = 0.0;
        }
    }

    auto t0 = clk::now();

    for (int i = 0; i < tam; ++i) {
        for (int j = 0; j < tam; ++j) {
            for (int k = 0; k < tam; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    auto t1 = clk::now();
    cout << "Tiempo mult: " << ms(t1 - t0).count() << " ms\n";

    return 0;
}
