# Thuật Toán 1: OpenMP Parallel For

## Mô Tả

Sử dụng **data parallelism** với OpenMP parallel for loop và static scheduling. Đây là cách song song hóa trực tiếp và phổ biến nhất.

## Approach: Data Parallelism

- **Paradigm**: Chia dữ liệu (array) cho các threads
- **Work distribution**: Static - mỗi thread biết trước phần nào cần xử lý
- **Synchronization**: Reduction clause tự động

## Code Chính

```c
#pragma omp parallel for schedule(static) reduction(+:sum)
for (int i = 0; i < n; i++) {
    sum += a[i] * b[i];
}
```

## Cách Hoạt Động

```
Array: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
Thread count: 4

Static scheduling chia đều:
Thread 0: [0, 1, 2, 3]
Thread 1: [4, 5, 6, 7]
Thread 2: [8, 9, 10, 11]
Thread 3: [12, 13, 14, 15]

→ Mỗi thread tính sum local
→ OpenMP tự động merge results
```

## Ưu Điểm

✅ **Đơn giản nhất** - chỉ cần 1 dòng pragma
✅ **Overhead thấp** - work distribution tĩnh, không cần scheduling runtime
✅ **Cache-friendly** - mỗi thread xử lý vùng nhớ liên tục
✅ **Predictable** - performance nhất quán

## Nhược Điểm

⚠️ **Load imbalance** nếu work không đồng đều (không áp dụng cho dot product)
⚠️ **Static** - không thể adjust runtime

## Khi Nào Dùng?

✅ **Ideal cho:**
- Uniform workload (như dot product)
- Large datasets
- Simple iterations

## Compile & Run

```bash
gcc -fopenmp -o parallel_for.exe code.c
.\parallel_for.exe
```

## Hiệu Năng Mong Đợi

- **Speedup**: 3.5x - 5.0x với 8 threads
- **Efficiency**: ~0.5
- **Rating**: ⭐⭐⭐⭐⭐
