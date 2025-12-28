#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <string.h>

// Thuật toán 3: Parallel Outer Product (Column-wise Approach)

double** allocate_matrix(int rows, int cols) {
    double **mat = (double**)malloc(rows * sizeof(double*));
    for (int i = 0; i < rows; i++) {
        mat[i] = (double*)malloc(cols * sizeof(double));
    }
    return mat;
}

void free_matrix(double **mat, int rows) {
    for (int i = 0; i < rows; i++) {
        free(mat[i]);
    }
    free(mat);
}

void initialize_matrix(double **mat, int rows, int cols, double value) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat[i][j] = value;
        }
    }
}

// Outer product parallel matrix multiplication
void outer_product_matmul(double **A, double **B, double **C, int M, int K, int N) {
    // Initialize C to zero
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = 0.0;
        }
    }
    
    // Sum of outer products: C = sum(A[:,k] * B[k,:])
    for (int k = 0; k < K; k++) {
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                double temp = A[i][k] * B[k][j];
                // Vì collapse(2), mỗi (i,j) được xử lý bởi thread riêng
                // Không cần atomic vì không có race condition
                C[i][j] += temp;
            }
        }
    }
}

int main() {
    struct {
        int M, K, N;
        char name[30];
    } sizes[] = {
        {512, 512, 512, "512x512 (square)"},
        {1024, 1024, 1024, "1024x1024 (square)"},
        {1000, 500, 2000, "1000x500x2000 (rect)"},
        {2000, 1000, 500, "2000x1000x500 (rect)"}
    };
    
    int threads[] = {1, 2, 4, 8, 16};
    double results[4][5];
    
    printf("\n");
    printf("============================================================\n");
    printf("=== THUAT TOAN 3: OUTER PRODUCT (COLUMN-WISE) ===\n");
    printf("============================================================\n");
    
    for (int s = 0; s < 4; s++) {
        int M = sizes[s].M;
        int K = sizes[s].K;
        int N = sizes[s].N;
        
        double **A = allocate_matrix(M, K);
        double **B = allocate_matrix(K, N);
        double **C = allocate_matrix(M, N);
        
        initialize_matrix(A, M, K, 1.0);
        initialize_matrix(B, K, N, 2.0);
        
        for (int t = 0; t < 5; t++) {
            omp_set_num_threads(threads[t]);
            
            double start = omp_get_wtime();
            outer_product_matmul(A, B, C, M, K, N);
            results[s][t] = omp_get_wtime() - start;
        }
        
        free_matrix(A, M);
        free_matrix(B, K);
        free_matrix(C, M);
    }
    
    printf("\n--- BANG 1: THOI GIAN CHAY (giay) ---\n");
    printf("%-25s%-12s%-12s%-12s%-12s%-12s\n", "Size", "T=1", "T=2", "T=4", "T=8", "T=16");
    printf("--------------------------------------------------------------------------------\n");
    for(int s=0; s<4; s++) {
        printf("%-25s", sizes[s].name);
        for(int t=0; t<5; t++) printf("%-12.6f", results[s][t]);
        printf("\n");
    }
    
    printf("\n--- BANG 2: TANG TOC (Speedup) ---\n");
    printf("%-25s%-12s%-12s%-12s%-12s\n", "Size", "S(2)", "S(4)", "S(8)", "S(16)");
    printf("--------------------------------------------------------------------------------\n");
    for(int s=0; s<4; s++) {
        printf("%-25s", sizes[s].name);
        for(int t=1; t<5; t++) printf("%-12.2f", results[s][0]/results[s][t]);
        printf("\n");
    }
    
    printf("\n--- BANG 3: HIEU SUAT (Efficiency) ---\n");
    printf("%-25s%-12s%-12s%-12s%-12s\n", "Size", "E(2)", "E(4)", "E(8)", "E(16)");
    printf("--------------------------------------------------------------------------------\n");
    for(int s=0; s<4; s++) {
        printf("%-25s", sizes[s].name);
        for(int t=1; t<5; t++) printf("%-12.4f", (results[s][0]/results[s][t])/threads[t]);
        printf("\n");
    }
    printf("\n============================================================\n");
    
    return 0;
}
