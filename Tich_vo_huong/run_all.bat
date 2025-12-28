@echo off
echo ========================================
echo Running all 3 algorithms...
echo ========================================

echo.
echo [1/3] Running Parallel For algorithm...
echo ========================================
cd 01_parallel_for
parallel_for.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo.
echo [2/3] Running Tasks algorithm...
echo ========================================
cd 02_tasks
tasks.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo.
echo [3/3] Running Manual Work Division algorithm...
echo ========================================
cd 03_sections
sections.exe > ketqua.txt
type ketqua.txt
cd ..

echo.
echo ========================================
echo All algorithms completed!
echo Results saved in each folder's ketqua.txt
echo ========================================
pause
