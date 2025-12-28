# Thuật Toán 3: Outer Product (Column-wise)

## Approach: Sum of Outer Products

Ma trận kết quả là **tổng các outer products**: C = Σ(A[:,k] × B[k,:])

## Code Chính

```c
// Initialize C = 0
for (int k = 0; k < K; k++) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] += A[i][k] * B[k][j];
        }
    }
}
```

## Ưu Điểm

✅ **Paradigm khác** - cách tiếp cận độc đáo
✅ **Sequential K loop** - dễ kiểm soát
✅ **Parallel trên M×N** - good để parallelization

## Nhược Điểm

⚠️ **K iterations** - loop ngoài không parallel
⚠️ **Có thể chậm hơn** - do overhead của nhiều lần parallel regions
⚠️ **Memory bandwidth** - multiple writes vào C

## Hiệu Năng Mong Đợi

- **Speedup**: 2x - 5x với 8 threads
- **Efficiency**: ~0.3 - 0.5
- **Rating**: ⭐⭐⭐ (Interesting approach)

## Compile & Run

```bash
gcc -fopenmp -o outer.exe code.c
.\outer.exe
```

## Note

Approach này tốt khi K nhỏ. Với K lớn, có nhiều lần fork/join overhead.
