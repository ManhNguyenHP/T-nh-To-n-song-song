# Thuật Toán 2: Tiled/Blocked Parallel (Cache-Optimized)

## Approach: Blocking + Parallelization

Chia ma trận thành **tiles/blocks** nhỏ để tối ưu cache locality, kết hợp với parallelization.

## Code Chính

```c
#define TILE_SIZE 64

#pragma omp parallel for collapse(2)
for (int ii = 0; ii < M; ii += TILE_SIZE) {
    for (int jj = 0; jj < N; jj += TILE_SIZE) {
        for (int kk = 0; kk < K; kk += TILE_SIZE) {
            // Tính tile nhỏ (fits in cache)
            for (int i = ii; i < min(ii+TILE_SIZE, M); i++) {
                for (int j = jj; j < min(jj+TILE_SIZE, N); j++) {
                    for (int k = kk; k < min(kk+TILE_SIZE, K); k++) {
                        C[i][j] += A[i][k] * B[k][j];
                    }
                }
            }
        }
    }
}
```

## Ưu Điểm

✅ **Cache-friendly** - tiles fit in L1/L2 cache
✅ **Giảm cache misses** - reuse data hiệu quả
✅ **Nhanh nhất** cho ma trận lớn

## Nhược Điểm

⚠️ **Code phức tạp** - 6 vòng lặp lồng nhau
⚠️ **Tuning TILE_SIZE** - cần chọn phù hợp với cache

## Hiệu Năng Mong Đợi

- **Speedup**: 4x - 8x với 8 threads
- **Efficiency**: ~0.5 - 0.7
- **Rating**: ⭐⭐⭐⭐⭐ (Tốt nhất cho ma trận lớn)

## Compile & Run

```bash
gcc -fopenmp -o tiled.exe code.c
.\tiled.exe
```

## Note

TILE_SIZE = 64 phù hợp với hầu hết CPUs (L1 cache ~32KB). Có thể tune để tối ưu hơn.
