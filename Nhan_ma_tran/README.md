# Nhân Ma Trận Song Song - 3 Thuật Toán

## Giới Thiệu

Project so sánh **3 thuật toán song song** khác nhau để nhân ma trận sử dụng OpenMP.

**Đặc biệt:** Hỗ trợ **ma trận không vuông** (M×K) × (K×N) = (M×N)

## Cấu Trúc Project

```
Nhan_ma_tran/
├── README.md                    # File này
├── compile_all.bat              # Compile tất cả
├── run_all.bat                  # Chạy tất cả
│
├── 01_simple_parallel/          # Row-wise ⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
├── 02_tiled_parallel/           # Cache-optimized ⭐⭐⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
├── 03_outer_product/            # Column-wise ⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
└── so_sanh/                     # Phân tích
    └── bang_so_sanh.md
```

## 3 Thuật Toán

### 1. Simple Parallel (Row-wise)
```c
#pragma omp parallel for
for (int i = 0; i < M; i++) { ... }
```
- ✅ Đơn giản nhất
- ⚠️ Poor cache locality

### 2. Tiled/Blocked (Cache-Optimized)
```c
#pragma omp parallel for collapse(2)
for (ii = 0; ii < M; ii += TILE) {
    for (jj = 0; jj < N; jj += TILE) { ... }
}
```
- ✅ **Nhanh nhất** cho ma trận lớn
- ✅ Cache-friendly

### 3. Outer Product (Column-wise)
```c
for (k = 0; k < K; k++) {
    #pragma omp parallel for collapse(2)
    for (i,j) { C[i][j] += A[i][k]*B[k][j]; }
}
```
- ✅ Paradigm khác
- ⚠️ K iterations overhead

## Cách Sử Dụng

### Compile tất cả:
```bash
.\compile_all.bat
```

### Chạy tất cả:
```bash
.\run_all.bat
```

### Compile & chạy từng thuật toán:
```bash
cd 01_simple_parallel
gcc -fopenmp -o simple.exe code.c
.\simple.exe
```

## Kích Thước Test

| Ma trận | Kích thước | Loại |
|---------|------------|------|
| 1 | 512×512×512 | Vuông nhỏ |
| 2 | 1024×1024×1024 | Vuông trung |
| 3 | 1000×500×2000 | Rectangular |
| 4 | 2000×1000×500 | Rectangular |

## So Sánh Nhanh

| Thuật toán | Speedup (dự kiến) | Complexity | Rating |
|------------|-------------------|------------|--------|
| Simple | 3x - 6x | ⭐ Simple | ⭐⭐⭐ |
| Tiled | 4x - 8x | ⭐⭐⭐ Medium | ⭐⭐⭐⭐⭐ |
| Outer | 2x - 5x | ⭐⭐ Simple | ⭐⭐⭐ |

## Requirements

- GCC với OpenMP
- Windows
- Multi-core CPU

## License

Educational/Research purpose
