@echo off
echo ===== Compilando Puzzle Solver =====
g++ -std=c++17 -O3 -Wall -I src ^
    src/main.cpp ^
    src/puzzle/state.cpp ^
    src/algorithms/astar.cpp ^
    src/algorithms/idaStar.cpp ^
    -o puzzle_solver.exe
if %ERRORLEVEL% == 0 (
    echo [OK] Compilacao concluida: puzzle_solver.exe
) else (
    echo [ERRO] Falha na compilacao!
    exit /b 1
)
