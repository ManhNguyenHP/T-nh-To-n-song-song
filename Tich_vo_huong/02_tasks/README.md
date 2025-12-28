# Thuật Toán 2: OpenMP Tasks (Divide-and-Conquer)

## Mô Tả

Sử dụng **task parallelism** với recursive divide-and-conquer strategy. Array được chia đệ quy thành các tasks nhỏ hơn.

## Approach: Task Parallelism

- **Paradigm**: Chia công việc (tasks) không phải dữ liệu
- **Work distribution**: Dynamic - tasks được schedule linh hoạt
- **Structure**: Tree-based recursive decomposition

## Code Chính

```c
double dot_tasks_recursive(double *a, double *b, int start, int end) {
    if (end - start <= THRESHOLD) {
        // Base case: tính trực tiếp
        double sum = 0.0;
        for (int i = start; i < end; i++)
            sum += a[i] * b[i];
        return sum;
    }
    
    // Recursive case: tạo 2 tasks
    int mid = start + (end - start) / 2;
    double sum1, sum2;
    
    #pragma omp task shared(sum1)
    sum1 = dot_tasks_recursive(a, b, start, mid);
    
    #pragma omp task shared(sum2)
    sum2 = dot_tasks_recursive(a, b, mid, end);
    
    #pragma omp taskwait
    return sum1 + sum2;
}
```

## Cách Hoạt Động

```
Array: [0..15]
            │
    ┌───────┴───────┐
 [0..7]          [8..15]
    │               │
┌───┴───┐       ┌───┴───┐
[0..3] [4..7]  [8..11] [12..15]

→ Tasks được tạo đệ quy
→ Runtime schedule tasks lên threads có sẵn
→ Merge kết quả theo tree
```

## Ưu Điểm

✅ **Flexible scheduling** - tasks được distribute động
✅ **Load balancing** - tự động điều chỉnh workload
✅ **Scalable** - hoạt động tốt với số threads khác nhau
✅ **Elegant** - code rõ ràng với recursive structure

## Nhược Điểm

⚠️ **Task creation overhead** - tạo nhiều tasks
⚠️ **Stack overhead** - recursive calls
⚠️ **Threshold tuning** - cần chọn THRESHOLD phù hợp

## Khi Nào Dùng?

✅ **Ideal cho:**
- Recursive problems
- Irregular workload
- Unknown workload distribution

⚠️ **Cho dot product:**
- Workload đồng đều → overhead không cần thiết
- Nhưng minh họa task parallelism tốt

## Compile & Run

```bash
gcc -fopenmp -o tasks.exe code.c
.\tasks.exe
```

## Hiệu Năng Mong Đợi

- **Speedup**: 2.5x - 4.0x với 8 threads
- **Efficiency**: ~0.4
- **Rating**: ⭐⭐⭐⭐

**Note:** Chậm hơn Parallel For do task overhead, nhưng flexible hơn cho problems phức tạp.
