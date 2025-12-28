#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void multiply(int n, double *A, double *B, double *C) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0;
            for (int k = 0; k < n; k++) sum += A[i * n + k] * B[k * n + j];
            C[i * n + j] = sum;
        }
    }
}

int main() {
    int N_list[] = {512, 1024, 1536, 2048}; // Thay đổi N tại đây
    int T_list[] = {1, 2, 4, 8, 16};
    double results[4][5]; 

    for (int i = 0; i < 4; i++) {
        int n = N_list[i];
        double A = (double)malloc(n * n * sizeof(double));
        double B = (double)malloc(n * n * sizeof(double));
        double C = (double)malloc(n * n * sizeof(double));

        for (int j = 0; j < 5; j++) {
            omp_set_num_threads(T_list[j]);
            double start = omp_get_wtime();
            multiply(n, A, B, C);
            results[i][j] = omp_get_wtime() - start;
        }
        free(A); free(B); free(C);
    }

    // IN BẢNG THÔNG SỐ CHO LATEX
    printf("\n--- THUAT TOAN: SIMPLE PARALLEL ---\n");
    printf("\n[Mục 6] Bang du lieu: Thoi gian chay (giay)\n");
    for(int i=0; i<4; i++) {
        printf("N=%d | ", N_list[i]);
        for(int j=0; j<5; j++) printf("%.4f | ", results[i][j]);
        printf("\n");
    }

    printf("\n[Mục 7] Bang du lieu: Tang toc (Speedup)\n");
    for(int i=0; i<4; i++) {
        printf("N=%d | ", N_list[i]);
        for(int j=1; j<5; j++) printf("%.2f | ", results[i][0] / results[i][j]);
        printf("\n");
    }

    printf("\n[Mục 8] Bang du lieu: Hieu suat (Efficiency)\n");
    for(int i=0; i<4; i++) {
        printf("N=%d | ", N_list[i]);
        for(int j=1; j<5; j++) printf("%.2f | ", (results[i][0] / results[i][j]) / T_list[j]);
        printf("\n");
    }
    return 0;
}
