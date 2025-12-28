# Thuật Toán 3: Manual Work Division

## Mô Tả

Chia thủ công array thành các phần, mỗi thread xử lý 1 phần riêng biệt. Approach đơn giản và trực tiếp.

## Approach: Explicit Partitioning

- **Paradigm**: Manual data distribution
- **Work distribution**: Explicit - tự tính index ranges
- **Structure**: No OpenMP loop constructs, pure parallel regions

## Code Chính

```c
double *partial_sums = calloc(num_threads, sizeof(double));
int chunk_size = n / num_threads;

#pragma omp parallel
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

// Merge
double total = 0.0;
for (int i = 0; i < num_threads; i++) {
    total += partial_sums[i];
}
```

## Cách Hoạt Động

```
Array: [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
Threads: 4

Manual division:
Thread 0: start=0,  end=4   → partial_sums[0]
Thread 1: start=4,  end=8   → partial_sums[1]
Thread 2: start=8,  end=12  → partial_sums[2]
Thread 3: start=12, end=16  → partial_sums[3]

→ Merge: total = sum of partial_sums
```

## Ưu Điểm

✅ **Full control** - tự quản lý mọi thứ
✅ **No contention** - mỗi thread write vào vị trí riêng
✅ **Cache-friendly** - sequential access pattern
✅ **Dễ debug** - logic rõ ràng, explicit

## Nhược Điểm

⚠️ **Code dài hơn** - phải tự manage indices
⚠️ **Manual** - dễ bugs (off-by-one, phần dư)
⚠️ **Extra memory** - cần array partial_sums
⚠️ **Sequential merge** - merge step không parallel

## Khi Nào Dùng?

✅ **Ideal cho:**
- Cần control chi tiết distribution
- Custom load balancing schemes
- Educational purposes

⚠️ **Cho dot product:**
- Workload đồng đều → parallel for đơn giản hơn
- Nhưng minh họa manual parallelization tốt

## Compile & Run

```bash
gcc -fopenmp -o sections.exe code.c
.\sections.exe
```

## Hiệu Năng Mong Đợi

- **Speedup**: 3.0x - 4.5x với 8 threads
- **Efficiency**: ~0.45
- **Rating**: ⭐⭐⭐⭐

**Note:** Tốt nhưng phức tạp hơn Parallel For cho cùng performance.
