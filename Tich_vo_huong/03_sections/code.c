#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// Thuật toán 3: OpenMP Sections với Fixed Work Division
double dot_sections(double *a, double *b, int n) {
    int num_threads = omp_get_max_threads();
    if (num_threads > 8) num_threads = 8;  // Limit to 8 sections
    
    double *partial_sums = (double*)calloc(num_threads, sizeof(double));
    int chunk_size = n / num_threads;
    
    #pragma omp parallel num_threads(num_threads)
    {
        int tid = omp_get_thread_num();
        int start = tid * chunk_size;
        int end = (tid == num_threads - 1) ? n : start + chunk_size;
        
        double local_sum = 0.0;
        for (int i = start; i < end; i++) {
            local_sum += a[i] * b[i];
        }
        partial_sums[tid] = local_sum;
    }
    
    // Merge results
    double total = 0.0;
    for (int i = 0; i < num_threads; i++) {
        total += partial_sums[i];
    }
    
    free(partial_sums);
    return total;
}

int main() {
    long sizes[] = {1000000, 5000000, 10000000, 50000000};
    int threads[] = {1, 2, 4, 8, 16};
    double results[4][5];

    printf("\n");
    printf("============================================================\n");
    printf("=== THUAT TOAN 3: MANUAL WORK DIVISION ===\n");
    printf("============================================================\n");

    for (int i = 0; i < 4; i++) {
        double *a = (double*)malloc(sizes[i] * sizeof(double));
        double *b = (double*)malloc(sizes[i] * sizeof(double));
        for (int k = 0; k < sizes[i]; k++) { a[k] = 1.0; b[k] = 2.0; }

        for (int j = 0; j < 5; j++) {
            omp_set_num_threads(threads[j]);
            double start = omp_get_wtime();
            for(int r = 0; r < 10; r++) dot_sections(a, b, sizes[i]);
            results[i][j] = (omp_get_wtime() - start) / 10.0;
        }
        free(a); free(b);
    }

    printf("\n--- BANG 1: THOI GIAN CHAY (giay) ---\n");
    printf("%-12s%-12s%-12s%-12s%-12s%-12s\n", "Size", "T=1", "T=2", "T=4", "T=8", "T=16");
    printf("--------------------------------------------------------------------\n");
    for(int i=0; i<4; i++) {
        printf("%-12ld", sizes[i]);
        for(int j=0; j<5; j++) printf("%-12.6f", results[i][j]);
        printf("\n");
    }

    printf("\n--- BANG 2: TANG TOC (Speedup) ---\n");
    printf("%-12s%-12s%-12s%-12s%-12s\n", "Size", "S(2)", "S(4)", "S(8)", "S(16)");
    printf("--------------------------------------------------------------------\n");
    for(int i=0; i<4; i++) {
        printf("%-12ld", sizes[i]);
        for(int j=1; j<5; j++) printf("%-12.2f", results[i][0]/results[i][j]);
        printf("\n");
    }

    printf("\n--- BANG 3: HIEU SUAT (Efficiency) ---\n");
    printf("%-12s%-12s%-12s%-12s%-12s\n", "Size", "E(2)", "E(4)", "E(8)", "E(16)");
    printf("--------------------------------------------------------------------\n");
    for(int i=0; i<4; i++) {
        printf("%-12ld", sizes[i]);
        for(int j=1; j<5; j++) printf("%-12.4f", (results[i][0]/results[i][j])/threads[j]);
        printf("\n");
    }
    printf("\n============================================================\n");
    return 0;
}
