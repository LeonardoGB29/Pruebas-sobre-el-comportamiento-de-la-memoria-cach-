#include <iostream>
#include <chrono>
using namespace std;

using clk = chrono::steady_clock;
using ms  = chrono::duration<double, milli>;

const int MAX = 1000; // capacidad máxima

int main() {
    int tam, BS;
    cout << "Tam de las matrices: ";
    cin >> tam;
    if (tam > MAX) tam = MAX;

    cout << "Tam de bloque (BS): ";
    cin >> BS;
    
    if (BS <= 0) BS = 64;
    if (BS > tam) BS = tam;

    static double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    for (int i = 0; i < tam; ++i) {
        for (int j = 0; j < tam; ++j) {
            A[i][j] = (i % 7);
            B[i][j] = (i % 11);
            C[i][j] = 0.0;
        }
    }

    for (int i = 0; i < tam; ++i)
        for (int j = 0; j < tam; ++j)
            C[i][j] = 0.0;

    auto t0 = clk::now();

    for (int i = 0; i < tam; ++i) {
        for (int j = 0; j < tam; ++j) {
            for (int k = 0; k < tam; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    auto t1 = clk::now();
    double t_class = ms(t1 - t0).count();

    // ======= Multiplicación por bloques (seis bucles) =======
    for (int i = 0; i < tam; ++i)
        for (int j = 0; j < tam; ++j)
            C[i][j] = 0.0;

    auto t2 = clk::now();

    for (int ii = 0; ii < tam; ii += BS) {
        int i_end = (ii + BS < tam) ? (ii + BS) : tam;

        for (int jj = 0; jj < tam; jj += BS) {
            int j_end = (jj + BS < tam) ? (jj + BS) : tam;

            for (int kk = 0; kk < tam; kk += BS) {
                int k_end = (kk + BS < tam) ? (kk + BS) : tam;

                for (int i = ii; i < i_end; ++i) {
                    for (int j = jj; j < j_end; ++j) {
                        for (int k = kk; k < k_end; ++k) {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }

    auto t3 = clk::now();
    double t_block = ms(t3 - t2).count();


    cout << "Clasico: " << t_class << " ms\n";
    cout << "Bloques (BS=" << BS << "): " << t_block << " ms\n";

    return 0;
}
