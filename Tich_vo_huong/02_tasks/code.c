#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// Thuật toán 2: OpenMP Tasks với Divide-and-Conquer
#define THRESHOLD 100000  // Threshold để stop recursion

double dot_tasks_recursive(double *a, double *b, int start, int end) {
    if (end - start <= THRESHOLD) {
        // Base case: tính trực tiếp
        double sum = 0.0;
        for (int i = start; i < end; i++) {
            sum += a[i] * b[i];
        }
        return sum;
    }
    
    // Recursive case: chia thành 2 tasks
    int mid = start + (end - start) / 2;
    double sum1 = 0.0, sum2 = 0.0;
    
    #pragma omp task shared(sum1)
    sum1 = dot_tasks_recursive(a, b, start, mid);
    
    #pragma omp task shared(sum2)
    sum2 = dot_tasks_recursive(a, b, mid, end);
    
    #pragma omp taskwait
    return sum1 + sum2;
}

double dot_tasks(double *a, double *b, int n) {
    double result;
    #pragma omp parallel
    {
        #pragma omp single
        result = dot_tasks_recursive(a, b, 0, n);
    }
    return result;
}

int main() {
    long sizes[] = {1000000, 5000000, 10000000, 50000000};
    int threads[] = {1, 2, 4, 8, 16};
    double results[4][5];

    printf("\n");
    printf("============================================================\n");
    printf("=== THUAT TOAN 2: OPENMP TASKS (DIVIDE-AND-CONQUER) ===\n");
    printf("============================================================\n");

    for (int i = 0; i < 4; i++) {
        double *a = (double*)malloc(sizes[i] * sizeof(double));
        double *b = (double*)malloc(sizes[i] * sizeof(double));
        for (int k = 0; k < sizes[i]; k++) { a[k] = 1.0; b[k] = 2.0; }

        for (int j = 0; j < 5; j++) {
            omp_set_num_threads(threads[j]);
            double start = omp_get_wtime();
            for(int r = 0; r < 10; r++) dot_tasks(a, b, sizes[i]);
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
