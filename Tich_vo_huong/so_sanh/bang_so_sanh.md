# So Sánh 3 Thuật Toán Song Song

## Tổng Quan

Bảng so sánh 3 **APPROACH KHÁC NHAU** trong parallel programming để tính dot product.

## So Sánh Paradigm

| Thuật toán | Paradigm | Work Distribution | Scheduling |
|------------|----------|-------------------|------------|
| Parallel For | Data parallelism | Static chunks | Compile-time |
| Tasks | Task parallelism | Recursive split | Runtime dynamic |
| Manual | Explicit partition | Fixed chunks | Manual |

## So Sánh Hiệu Năng

### Speedup Dự Kiến (Vector 10M, 8 threads)

| Thuật toán | Time (1T) | Time (8T) | Speedup | Efficiency |
|------------|-----------|-----------|---------|------------|
| Parallel For | 0.020s  | 0.005s    | 4.0x    | 0.50       |
| Tasks        | 0.020s  | 0.007s    | 2.9x    | 0.36       |
| Manual       | 0.020s  | 0.006s    | 3.3x    | 0.41       |

## So Sánh Code

### Lines of Code

| Thuật toán | Core Logic | Total LOC | Complexity |
|------------|------------|-----------|------------|
| Parallel For | 4 lines  | ~10       | ⭐ Đơn giản |
| Tasks        | 20 lines | ~30       | ⭐⭐⭐ Vừa |
| Manual       | 15 lines | ~25       | ⭐⭐ Đơn giản |

## Ưu & Nhược Điểm Chi Tiết

### 1. Parallel For (Data Parallelism)

✅ **Ưu điểm:**
- Đơn giản nhất - 1 pragma line
- Nhanh nhất cho uniform workload
- Compiler tự optimize
- Overhead thấp nhấtnhất

❌ **Nhược điểm:**
- Ít flexibility
- Phù hợp nhất với simple loops

**Khi nào dùng:**
- ✅ Uniform, independent iterations
- ✅ Simple computations
- ✅ Production code

---

### 2. Tasks (Task Parallelism)

✅ **Ưu điểm:**
- Dynamic load balancing
- Elegant cho recursive problems
- Flexible scheduling
- Scalable

❌ **Nhược điểm:**
- Task creation overhead
- Stack overhead (recursion)
- Cần tune THRESHOLD
- Chậm hơn cho simple cases

**Khi nào dùng:**
- ✅ Recursive algorithms
- ✅ Irregular workload
- ✅ Tree/graph processing
- ❌ KHÔNG cho uniform array operations

---

### 3. Manual Division (Explicit Partition)

✅ **Ưu điểm:**
- Full control over distribution
- No contention during compute
- Cache-friendly
- Educational value cao

❌ **Nhược điểm:**
- Code phức tạp hơn
- Phải allocate extra memory
- Sequential merge
- Dễ bugs (index calculations)

**Khi nào dùng:**
- ✅ Custom load balancing
- ✅ Understanding parallelism
- ⚠️ Khi parallel for không đủ control

## Ranking

### Tốc Độ (cho Dot Product)
1. 🥇 **Parallel For** - Nhanh nhất
2. 🥈 **Manual** - Gần với Parallel For
3. 🥉 **Tasks** - Chậm nhất (overhead)

### Đơn Giản
1. 🥇 **Parallel For** - Cực kỳ đơn giản
2. 🥈 **Manual** - Trung bình
3. 🥉 **Tasks** - Phức tạp nhất

### Linh Hoạt
1. 🥇 **Tasks** - Rất flexible
2. 🥈 **Manual** - Có control
3. 🥉 **Parallel For** - Ít flexible

### Khuyến Nghị Chung
1. 🥇 **Parallel For** - Dùng mặc định
2. 🥈 **Manual** - Khi cần custom control
3. 🥈 **Tasks** - Cho recursive problems

## 3 Paradigms Khác Nhau

### Data Parallelism (Parallel For)
```
Concept: Chia DỮ LIỆU cho threads
Example: Mỗi thread xử lý 1 phần của array
```

### Task Parallelism (Tasks)
```
Concept: Chia CÔNG VIỆC thành tasks
Example: Tasks nhỏ được schedule động lên threads
```

### Explicit Parallelism (Manual)
```
Concept: Tự tay quản lý MỌI THỨ
Example: Tự tính indices, tự merge
```

## Kết Luận

**3 cách tiếp cận khác nhau:**
- Parallel For: **Compiler làm hộ** → Simple & Fast
- Tasks: **Runtime schedule** → Flexible
- Manual: **Bạn làm mọi thứ** → Full control

**Cho Dot Product:**
- ✅ Dùng **Parallel For** (best choice)
- 📚 Học **Tasks** cho recursive problems
- 🎓 Học **Manual** để hiểu sâu hơn

**Golden Rule:**
> "Different problems need different paradigms. Dot product is simple → use Parallel For. Recursive problems → consider Tasks. Need special control → go Manual."
