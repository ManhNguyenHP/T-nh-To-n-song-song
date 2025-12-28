@echo off
echo ========================================
echo Compiling all 3 algorithms...
echo ========================================

cd 01_parallel_for
gcc -fopenmp -o parallel_for.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 1: Parallel For compiled
) else (
    echo [FAIL] Algorithm 1: Parallel For failed to compile
)
cd ..

cd 02_tasks
gcc -fopenmp -o tasks.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 2: Tasks compiled
) else (
    echo [FAIL] Algorithm 2: Tasks failed to compile
)
cd ..

cd 03_sections
gcc -fopenmp -o sections.exe code.c
if %errorlevel% equ 0 (
    echo [OK] Algorithm 3: Sections compiled
) else (
    echo [FAIL] Algorithm 3: Sections failed to compile
)
cd ..

echo.
echo ========================================
echo Compilation complete!
echo ========================================
pause
