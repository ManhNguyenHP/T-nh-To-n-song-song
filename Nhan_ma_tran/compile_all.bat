@echo off
echo ========================================
echo Compiling all 3 matrix algorithms...
echo ========================================

cd 01_simple_parallel
gcc -fopenmp -o simple.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 1: Simple Parallel compiled
) else (
    echo [FAIL] Algorithm 1: Simple Parallel failed to compile
)
cd ..

cd 02_tiled_parallel
gcc -fopenmp -o tiled.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 2: Tiled Parallel compiled
) else (
    echo [FAIL] Algorithm 2: Tiled Parallel failed to compile
)
cd ..

cd 03_outer_product
gcc -fopenmp -o outer.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 3: Outer Product compiled
) else (
    echo [FAIL] Algorithm 3: Outer Product failed to compile
)
cd ..

echo.
echo ========================================
echo Compilation complete!
echo ========================================
pause
