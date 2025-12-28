#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define TILE 32

void multiply(int n, double *A, double *B, double *C) {
    #pragma omp parallel for collapse(2)
    for (int ih = 0; ih < n; ih += TILE) {
        for (int jh = 0; jh < n; jh += TILE) {
            for (int kh = 0; kh < n; kh += TILE) {
                for (int i = ih; i < ih + TILE && i < n; i++) {
                    for (int k = kh; k < kh + TILE && k < n; k++) {
                        double r = A[i * n + k];
                        for (int j = jh; j < jh + TILE && j < n; j++) 
                            C[i * n + j] += r * B[k * n + j];
                    }
                }
            }
        }
    }
}

int main() {
    int N_list[] = {512, 1024, 1536, 2048};
    int T_list[] = {1, 2, 4, 8, 16};
    double results[4][5];

    for (int i = 0; i < 4; i++) {
        int n = N_list[i];
        double A = (double)malloc(n * n * sizeof(double));
        double B = (double)malloc(n * n * sizeof(double));
        double C = (double)calloc(n * n, sizeof(double));

        for (int j = 0; j < 5; j++) {
            omp_set_num_threads(T_list[j]);
            double start = omp_get_wtime();
            multiply(n, A, B, C);
            results[i][j] = omp_get_wtime() - start;
        }
        free(A); free(B); free(C);
    }

    printf("\n--- THUAT TOAN: TILED PARALLEL ---\n");
    // (Phần in bảng tương tự như File 1)
    // Coppy các lệnh printf bảng ở File 1 vào đây
    return 0;
}