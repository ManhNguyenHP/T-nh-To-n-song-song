# Thuật Toán 1: Simple Parallel (Row-wise)

## Approach: Row-wise Parallelization

Chia công việc theo **hàng** - mỗi thread tính một số hàng của ma trận kết quả.

## Code Chính

```c
#pragma omp parallel for
for (int i = 0; i < M; i++) {       // Mỗi thread xử lý một số hàng
    for (int j = 0; j < N; j++) {
        double sum = 0.0;
        for (int k = 0; k < K; k++) {
            sum += A[i][k] * B[k][j];
        }
        C[i][j] = sum;
    }
}
```

## Ưu Điểm

✅ **Đơn giản nhất** - triển khai trực tiếp
✅ **Dễ hiểu** - logic rõ ràng
✅ **Load balancing tự động** - OpenMP schedule

## Nhược Điểm

⚠️ **Poor cache locality** - B được truy cập theo cột (column-wise)
⚠️ **Memory bandwidth** - mỗi element của B được đọc nhiều lần

## Hiệu Năng Mong Đợi

- **Speedup**: 3x - 6x với 8 threads
- **Efficiency**: ~0.4 - 0.6
- **Rating**: ⭐⭐⭐ (Tốt cho ma trận nhỏ/trung)

## Compile & Run

```bash
gcc -fopenmp -o simple.exe code.c
.\simple.exe
```
