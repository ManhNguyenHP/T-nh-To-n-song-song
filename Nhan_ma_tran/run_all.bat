@echo off
echo ========================================
echo Running all 3 matrix algorithms...
echo ========================================

echo.
echo [1/3] Running Simple Parallel algorithm...
echo ========================================
cd 01_simple_parallel
simple.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo.
echo [2/3] Running Tiled Parallel algorithm...
echo ========================================
cd 02_tiled_parallel
tiled.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo.
echo [3/3] Running Outer Product algorithm...
echo ========================================
cd 03_outer_product
outer.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo ========================================
echo All algorithms completed!
echo Results saved in each folder's ketqua.txt
echo ========================================
pause
