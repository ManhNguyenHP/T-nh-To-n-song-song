# Parallel Computing Algorithms - OpenMP

Đồ án môn học **Tính Toán Song Song** - Đại học Bách Khoa Hà Nội

## 📚 Nội dung

Project so sánh các thuật toán song song khác nhau cho 2 bài toán:

### 1. Tích Vô Hướng (Dot Product)
So sánh 3 approaches:
- **Parallel For** (Data Parallelism) - ⭐⭐⭐⭐⭐
- **Tasks** (Task Parallelism) - ⭐⭐⭐⭐
- **Manual Division** (Explicit Partition) - ⭐⭐⭐⭐

### 2. Nhân Ma Trận (Matrix Multiplication)
So sánh 3 approaches:
- **Simple Parallel** (Row-wise) - ⭐⭐⭐
- **Tiled/Blocked** (Cache-Optimized) - ⭐⭐⭐⭐⭐
- **Outer Product** (Column-wise) - ⭐⭐⭐

## 🚀 Kết quả nổi bật

### Tích Vô Hướng (N=50M, T=8):
- **Parallel For**: Speedup 5.64x, Efficiency 70.5% 🥇
- **Manual**: Speedup 5.31x, Efficiency 66.3% 🥈
- **Tasks**: Speedup 4.60x, Efficiency 57.5% 🥉

### Nhân Ma Trận (1024×1024, T=8):
- **Tiled**: Speedup 3.87x, Efficiency 48.4% 🥇
- **Simple**: Speedup 3.25x, Efficiency 40.6% 🥈
- **Outer Product**: Speedup 3.07x, Efficiency 38.4% 🥉

## 📁 Cấu trúc Project

```
TinhToanSongSong/
├── Tich_vo_huong/          # Dot Product
│   ├── 01_parallel_for/
│   ├── 02_tasks/
│   ├── 03_sections/
│   └── DANH_GIA_KET_QUA.md
│
├── Nhan_ma_tran/           # Matrix Multiplication
│   ├── 01_simple_parallel/
│   ├── 02_tiled_parallel/
│   ├── 03_outer_product/
│   └── DANH_GIA_KET_QUA.md
│
├── generate_charts.py      # Python script to generate charts
├── *.png                   # Generated charts
└── presentation_complete.tex  # LaTeX presentation
```

## 🛠️ Compilation & Execution

### Requirements:
- GCC với OpenMP support
- Python 3.x với matplotlib (cho charts)
- Windows OS

### Compile:
```bash
cd Tich_vo_huong
.\compile_all.bat

cd Nhan_ma_tran
.\compile_all.bat
```

### Run:
```bash
.\run_all.bat
```

## 📊 Visualization

Generate charts:
```bash
python generate_charts.py
```

## 📄 Documentation

- `DANH_GIA_KET_QUA.md` - Detailed performance analysis
- `presentation_complete.tex` - LaTeX presentation slides
- Individual `README.md` in each algorithm folder

## 🎓 Educational Value

Project này minh họa:
- ✅ Different parallelization paradigms (Data, Task, Explicit)
- ✅ Cache optimization techniques (Tiling/Blocking)
- ✅ Performance analysis (Speedup, Efficiency)
- ✅ Tradeoffs between simplicity và performance

## 📈 Key Lessons

1. **Simple is often best**: Parallel For đơn giản nhưng hiệu quả nhất cho dot product
2. **Cache matters more than threads**: Tiled 2T > Simple 8T trong matrix mult
3. **Memory bandwidth is the bottleneck**: Đặc biệt với memory-bound problems
4. **Different problems need different approaches**: Task parallelism tốt cho recursive, không phải simple loops

## 👥 Team

Nhóm 17 - K68 - Đại học Bách Khoa Hà Nội

## 📜 License

Educational/Research purpose

---

**⭐ Star this repo if you find it helpful!**
