#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

double dot_simd(double *a, double *b, int n) {
    double sum = 0.0;
    #pragma omp parallel for simd reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

int main() {
    long sizes[] = {1000000, 5000000, 10000000, 50000000};
    int threads[] = {1, 2, 4, 8, 16};
    double results[4][5];

    printf("=== THUAT TOAN 2: PARALLEL SIMD ===\n");

    for (int i = 0; i < 4; i++) {
        double a = (double)malloc(sizes[i] * sizeof(double));
        double b = (double)malloc(sizes[i] * sizeof(double));
        for (int k = 0; k < sizes[i]; k++) { a[k] = 1.0; b[k] = 2.0; }

        for (int j = 0; j < 5; j++) {
            omp_set_num_threads(threads[j]);
            double start = omp_get_wtime();
            for(int r = 0; r < 10; r++) dot_simd(a, b, sizes[i]);
            results[i][j] = (omp_get_wtime() - start) / 10.0;
        }
        free(a); free(b);
    }

    printf("\n--- BANG 1: THOI GIAN CHAY (giay) ---\nSize\\T\t1\t\t2\t\t4\t\t8\t\t16\n");
    for(int i=0; i<4; i++) {
        printf("%ld\t", sizes[i]);
        for(int j=0; j<5; j++) printf("%.6f\t", results[i][j]);
        printf("\n");
    }

    printf("\n--- BANG 2: TANG TOC (Speedup) ---\nSize\\T\tS(2)\t\tS(4)\t\tS(8)\t\tS(16)\n");
    for(int i=0; i<4; i++) {
        printf("%ld\t", sizes[i]);
        for(int j=1; j<5; j++) printf("%.2fx\t\t", results[i][0]/results[i][j]);
        printf("\n");
    }

    printf("\n--- BANG 3: HIEU SUAT (Efficiency) ---\nSize\\T\tE(2)\t\tE(4)\t\tE(8)\t\tE(16)\n");
    for(int i=0; i<4; i++) {
        printf("%ld\t", sizes[i]);
        for(int j=1; j<5; j++) printf("%.2f\t\t", (results[i][0]/results[i][j])/threads[j]);
        printf("\n");
    }
    return 0;
}
