# Tính Toán Song Song - 3 Thuật Toán Tính Tích Vô Hướng

## Giới Thiệu

Project so sánh **3 THUẬT TOÁN SONG SONG KHÁC NHAU** để tính tích vô hướng (dot product) của 2 vector sử dụng OpenMP. Mỗi thuật toán sử dụng **APPROACH KHÁC NHAU** trong parallel programming.

## Cấu Trúc Project

```
TinhToanSongSong/
├── README.md                    # File này
├── compile_all.bat              # Compile tất cả
├── run_all.bat                  # Chạy tất cả
│
├── 01_parallel_for/             # Data Parallelism ⭐⭐⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
├── 02_tasks/                    # Task Parallelism ⭐⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
├── 03_sections/                 # Manual Division ⭐⭐⭐⭐
│   ├── code.c
│   ├── README.md
│   └── ketqua.txt
│
└── so_sanh/                     # Phân tích so sánh
    ├── bang_so_sanh.md
    └── phan_tich.md
```

## 3 Thuật Toán Song Song

### 1. Parallel For - Data Parallelism (01_parallel_for/)

**Approach:** Chia dữ liệu, mỗi thread xử lý 1 phần của array

```c
#pragma omp parallel for schedule(static) reduction(+:sum)
for (int i = 0; i < n; i++) {
    sum += a[i] * b[i];
}
```

- ✅ **Đơn giản nhất**, hiệu quả nhất
- ✅ Static scheduling, overhead thấp
- 🎯 **Khuyến nghị** cho uniform workload

---

### 2. Tasks - Task Parallelism (02_tasks/)

**Approach:** Chia công việc thành tasks, divide-and-conquer đệ quy

```c
double dot_tasks_recursive(a, b, start, end) {
    if (end - start <= THRESHOLD) {
        return compute_directly();
    }
    
    int mid = (start + end) / 2;
    #pragma omp task
    sum1 = dot_tasks_recursive(a, b, start, mid);
    
    #pragma omp task
    sum2 = dot_tasks_recursive(a, b, mid, end);
    
    #pragma omp taskwait
    return sum1 + sum2;
}
```

- ✅ Dynamic scheduling, flexible
- ⚠️ Task creation overhead
- 🎯 **Tốt cho** recursive problems, irregular workload

---

### 3. Manual Division - Explicit Partitioning (03_sections/)

**Approach:** Tự chia thủ công array cho các threads

```c
#pragma omp parallel
{
    int tid = omp_get_thread_num();
    int start = tid * chunk_size;
    int end = ...;
    
    double local_sum = 0.0;
    for (int i = start; i < end; i++) {
        local_sum += a[i] * b[i];
    }
    partial_sums[tid] = local_sum;
}
```

- ✅ Full control, no contention
- ⚠️ Code phức tạp hơn
- 🎯 **Tốt cho** custom load balancing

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
cd 01_parallel_for
gcc -fopenmp -o parallel_for.exe code.c
.\parallel_for.exe
```

## So Sánh Nhanh

| Thuật toán | Paradigm | Speedup (8T) | Độ phức tạp | Rating |
|------------|----------|--------------|-------------|--------|
| Parallel For | Data parallelism | 4.0x - 5.0x | ⭐ Simple | ⭐⭐⭐⭐⭐ |
| Tasks | Task parallelism | 2.5x - 4.0x | ⭐⭐⭐ Medium | ⭐⭐⭐⭐ |
| Manual | Explicit partition | 3.0x - 4.5x | ⭐⭐⭐⭐ Complex | ⭐⭐⭐⭐ |

## 3 Approaches Khác Nhau

### 1️⃣ Data Parallelism (Parallel For)
- **Foc us**: Chia **dữ liệu**
- **How**: Loop iterations được chia cho threads
- **Best for**: Uniform, independent iterations

### 2️⃣ Task Parallelism (Tasks)
- **Focus**: Chia **công việc**
- **How**: Tạo tasks độc lập, runtime schedule
- **Best for**: Recursive, irregular problems

### 3️⃣ Manual Parallelism (Sections)
- **Focus**: **Tự quản lý** everything
- **How**: Explicit partitioning và merging
- **Best for**: Custom optimization, learning

## Khuyến Nghị

**Cho Dot Product:**
- 🥇 **Dùng Parallel For** - Đơn giản, nhanh nhất
- 📚 **Học cả 3** - Hiểu different paradigms
- 🔧 **Tasks** cho recursive problems khác
- 🎓 **Manual** để hiểu parallel programming sâu hơn

## Requirements

- GCC với OpenMP support
- Windows (batch scripts)
- Multi-core CPU

## Tham Khảo

Chi tiết phân tích trong folder `so_sanh/`

## License

Educational/Research purpose
