import matplotlib.pyplot as plt
import numpy as np

# Set style
plt.style.use('seaborn-v0_8-darkgrid')
plt.rcParams['font.size'] = 11
plt.rcParams['axes.labelsize'] = 12
plt.rcParams['axes.titlesize'] = 14
plt.rcParams['legend.fontsize'] = 10

# ============================================================
# TÍCH VÔ HƯỚNG - Data từ kết quả thực tế
# ============================================================

# Data cho Parallel For (Algorithm 1)
threads = [1, 2, 4, 8, 16]
pfor_times = [0.128, 0.0607, 0.0372, 0.0227, 0.023]  # 50M
pfor_speedup = [1.0, 2.11, 3.44, 5.64, 5.57]
pfor_efficiency = [1.0, 1.0544, 0.8602, 0.7048, 0.3478]

# Data cho Tasks (Algorithm 2)
tasks_times = [0.121, 0.0595, 0.0419, 0.0263, 0.0236]  # 50M
tasks_speedup = [1.0, 2.03, 2.89, 4.60, 5.13]
tasks_efficiency = [1.0, 1.0168, 0.7220, 0.5751, 0.3204]

# Data cho Manual (Algorithm 3)
manual_times = [0.1199, 0.061, 0.0376, 0.0226, 0.0241]  # 50M
manual_speedup = [1.0, 1.97, 3.19, 5.31, 4.98]
manual_efficiency = [1.0, 0.9828, 0.7972, 0.6632, 0.3109]

# ============================================================
# NHÂN MA TRẬN - Data từ kết quả thực tế
# ============================================================

# Data cho Simple (1024x1024)
simple_times = [2.639, 1.383, 0.849, 0.813, 0.822]
simple_speedup = [1.0, 1.91, 3.11, 3.25, 3.21]
simple_efficiency = [1.0, 0.9535, 0.7785, 0.4057, 0.2009]

# Data cho Tiled (1024x1024)
tiled_times = [2.593, 1.312, 0.830, 0.670, 0.664]
tiled_speedup = [1.0, 1.98, 3.12, 3.87, 3.91]
tiled_efficiency = [1.0, 0.9882, 0.7810, 0.4838, 0.2441]

# Data cho Outer Product (1024x1024)
outer_times = [3.680, 1.830, 1.223, 1.198, 1.133]
outer_speedup = [1.0, 2.01, 3.01, 3.07, 3.25]
outer_efficiency = [1.0, 1.0055, 0.7522, 0.3840, 0.2030]

# ============================================================
# BIỂU ĐỒ 1: Speedup - Tích Vô Hướng
# ============================================================
fig, ax = plt.subplots(figsize=(10, 6))

ax.plot(threads, pfor_speedup, 'o-', linewidth=2, markersize=8, label='Parallel For', color='#2ecc71')
ax.plot(threads, tasks_speedup, 's-', linewidth=2, markersize=8, label='Tasks', color='#e74c3c')
ax.plot(threads, manual_speedup, '^-', linewidth=2, markersize=8, label='Manual Division', color='#3498db')
ax.plot(threads, threads, '--', linewidth=1.5, label='Linear (Ideal)', color='gray', alpha=0.7)

ax.set_xlabel('Number of Threads')
ax.set_ylabel('Speedup')
ax.set_title('Tích Vô Hướng: Speedup vs Threads (N=50M)')
ax.legend(loc='upper left')
ax.grid(True, alpha=0.3)
ax.set_xticks(threads)
ax.set_ylim(0, max(max(pfor_speedup), max(threads)) + 1)

plt.tight_layout()
plt.savefig('dot_product_speedup.png', dpi=300, bbox_inches='tight')
print("✓ Saved: dot_product_speedup.png")
plt.close()

# ============================================================
# BIỂU ĐỒ 2: Efficiency - Tích Vô Hướng
# ============================================================
fig, ax = plt.subplots(figsize=(10, 6))

ax.plot(threads, pfor_efficiency, 'o-', linewidth=2, markersize=8, label='Parallel For', color='#2ecc71')
ax.plot(threads, tasks_efficiency, 's-', linewidth=2, markersize=8, label='Tasks', color='#e74c3c')
ax.plot(threads, manual_efficiency, '^-', linewidth=2, markersize=8, label='Manual Division', color='#3498db')
ax.axhline(y=1.0, linestyle='--', linewidth=1.5, label='100% Efficiency', color='gray', alpha=0.7)

ax.set_xlabel('Number of Threads')
ax.set_ylabel('Efficiency')
ax.set_title('Tích Vô Hướng: Efficiency vs Threads (N=50M)')
ax.legend(loc='upper right')
ax.grid(True, alpha=0.3)
ax.set_xticks(threads)
ax.set_ylim(0, 1.2)

plt.tight_layout()
plt.savefig('dot_product_efficiency.png', dpi=300, bbox_inches='tight')
print("✓ Saved: dot_product_efficiency.png")
plt.close()

# ============================================================
# BIỂU ĐỒ 3: Speedup - Nhân Ma Trận
# ============================================================
fig, ax = plt.subplots(figsize=(10, 6))

ax.plot(threads, tiled_speedup, 'o-', linewidth=2, markersize=8, label='Tiled (Cache-Opt)', color='#9b59b6')
ax.plot(threads, simple_speedup, 's-', linewidth=2, markersize=8, label='Simple (Row-wise)', color='#f39c12')
ax.plot(threads, outer_speedup, '^-', linewidth=2, markersize=8, label='Outer Product', color='#1abc9c')
ax.plot(threads, threads, '--', linewidth=1.5, label='Linear (Ideal)', color='gray', alpha=0.7)

ax.set_xlabel('Number of Threads')
ax.set_ylabel('Speedup')
ax.set_title('Nhân Ma Trận: Speedup vs Threads (1024×1024)')
ax.legend(loc='upper left')
ax.grid(True, alpha=0.3)
ax.set_xticks(threads)
ax.set_ylim(0, max(max(tiled_speedup), max(threads)) + 1)

plt.tight_layout()
plt.savefig('matrix_mult_speedup.png', dpi=300, bbox_inches='tight')
print("✓ Saved: matrix_mult_speedup.png")
plt.close()

# ============================================================
# BIỂU ĐỒ 4: Efficiency - Nhân Ma Trận
# ============================================================
fig, ax = plt.subplots(figsize=(10, 6))

ax.plot(threads, tiled_efficiency, 'o-', linewidth=2, markersize=8, label='Tiled (Cache-Opt)', color='#9b59b6')
ax.plot(threads, simple_efficiency, 's-', linewidth=2, markersize=8, label='Simple (Row-wise)', color='#f39c12')
ax.plot(threads, outer_efficiency, '^-', linewidth=2, markersize=8, label='Outer Product', color='#1abc9c')
ax.axhline(y=1.0, linestyle='--', linewidth=1.5, label='100% Efficiency', color='gray', alpha=0.7)

ax.set_xlabel('Number of Threads')
ax.set_ylabel('Efficiency')
ax.set_title('Nhân Ma Trận: Efficiency vs Threads (1024×1024)')
ax.legend(loc='upper right')
ax.grid(True, alpha=0.3)
ax.set_xticks(threads)
ax.set_ylim(0, 1.2)

plt.tight_layout()
plt.savefig('matrix_mult_efficiency.png', dpi=300, bbox_inches='tight')
print("✓ Saved: matrix_mult_efficiency.png")
plt.close()

# ============================================================
# BIỂU ĐỒ 5: So Sánh Tổng Hợp - Best Algorithm của mỗi problem
# ============================================================
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

# Subplot 1: Speedup comparison
ax1.plot(threads, pfor_speedup, 'o-', linewidth=2.5, markersize=10, 
         label='Dot Product (Parallel For)', color='#2ecc71')
ax1.plot(threads, tiled_speedup, 's-', linewidth=2.5, markersize=10, 
         label='Matrix Mult (Tiled)', color='#9b59b6')
ax1.plot(threads, threads, '--', linewidth=2, label='Linear (Ideal)', color='gray', alpha=0.7)

ax1.set_xlabel('Number of Threads', fontsize=12)
ax1.set_ylabel('Speedup', fontsize=12)
ax1.set_title('Speedup: Best Algorithm Comparison', fontsize=14, fontweight='bold')
ax1.legend(loc='upper left', fontsize=11)
ax1.grid(True, alpha=0.3)
ax1.set_xticks(threads)

# Subplot 2: Efficiency comparison
ax2.plot(threads, pfor_efficiency, 'o-', linewidth=2.5, markersize=10, 
         label='Dot Product (Parallel For)', color='#2ecc71')
ax2.plot(threads, tiled_efficiency, 's-', linewidth=2.5, markersize=10, 
         label='Matrix Mult (Tiled)', color='#9b59b6')
ax2.axhline(y=1.0, linestyle='--', linewidth=2, label='100% Efficiency', color='gray', alpha=0.7)

ax2.set_xlabel('Number of Threads', fontsize=12)
ax2.set_ylabel('Efficiency', fontsize=12)
ax2.set_title('Efficiency: Best Algorithm Comparison', fontsize=14, fontweight='bold')
ax2.legend(loc='upper right', fontsize=11)
ax2.grid(True, alpha=0.3)
ax2.set_xticks(threads)
ax2.set_ylim(0, 1.2)

plt.tight_layout()
plt.savefig('comparison_best_algorithms.png', dpi=300, bbox_inches='tight')
print("✓ Saved: comparison_best_algorithms.png")
plt.close()

# ============================================================
# BIỂU ĐỒ 6: Bar Chart - Speedup at T=8
# ============================================================
fig, ax = plt.subplots(figsize=(12, 6))

algorithms = ['Parallel\nFor', 'Tasks', 'Manual', 'Tiled', 'Simple', 'Outer\nProduct']
speedups = [5.64, 4.60, 5.31, 3.87, 3.25, 3.07]
colors = ['#2ecc71', '#e74c3c', '#3498db', '#9b59b6', '#f39c12', '#1abc9c']
problem_labels = ['Dot Product', 'Dot Product', 'Dot Product', 
                  'Matrix Mult', 'Matrix Mult', 'Matrix Mult']

bars = ax.bar(algorithms, speedups, color=colors, alpha=0.8, edgecolor='black', linewidth=1.5)

# Add value labels on bars
for i, (bar, speedup) in enumerate(zip(bars, speedups)):
    height = bar.get_height()
    ax.text(bar.get_x() + bar.get_width()/2., height + 0.1,
            f'{speedup:.2f}x',
            ha='center', va='bottom', fontsize=11, fontweight='bold')
    # Add problem label below
    ax.text(bar.get_x() + bar.get_width()/2., -0.3,
            problem_labels[i],
            ha='center', va='top', fontsize=9, style='italic', color='gray')

ax.set_ylabel('Speedup (T=8)', fontsize=12)
ax.set_title('So Sánh Speedup Tất Cả Thuật Toán (T=8 threads)', fontsize=14, fontweight='bold')
ax.axhline(y=8, linestyle='--', linewidth=1.5, label='Linear Speedup (8x)', color='red', alpha=0.6)
ax.legend(fontsize=10)
ax.grid(True, axis='y', alpha=0.3)
ax.set_ylim(0, 9)

plt.tight_layout()
plt.savefig('all_algorithms_speedup_bar.png', dpi=300, bbox_inches='tight')
print("✓ Saved: all_algorithms_speedup_bar.png")
plt.close()

print("\n" + "="*60)
print("✅ TẤT CẢ BIỂU ĐỒ ĐÃ ĐƯỢC TẠO THÀNH CÔNG!")
print("="*60)
print("\nDanh sách files:")
print("  1. dot_product_speedup.png")
print("  2. dot_product_efficiency.png")
print("  3. matrix_mult_speedup.png")
print("  4. matrix_mult_efficiency.png")
print("  5. comparison_best_algorithms.png")
print("  6. all_algorithms_speedup_bar.png")
print("\nSử dụng các file này trong LaTeX slides của bạn!")
