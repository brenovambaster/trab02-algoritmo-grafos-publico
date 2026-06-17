# Puzzle Solver — A* e IDA* para 8-Puzzle e 15-Puzzle

Implementação em C++17 dos algoritmos **A\*** e **IDA\*** para resolver o 8-puzzle e o 15-puzzle, com três heurísticas: Manhattan Distance, Misplaced Tiles e Linear Conflict.

---

## Estrutura do Projeto

```
puzzle_solver/
├── build.bat                        # Script de compilação (Windows)
├── CMakeLists.txt                   # Build com CMake (opcional)
├── puzzle_solver.exe                # Executável (gerado após compilar)
├── src/
│   ├── main.cpp
│   ├── puzzle/
│   │   ├── state.hpp / state.cpp    # Representação do estado
│   │   └── puzzleFactory.hpp        # Carregamento de instâncias
│   ├── algorithms/
│   │   ├── searchAlgorithm.hpp      # Interface base
│   │   ├── searchResult.hpp         # Estrutura de resultado
│   │   ├── astar.hpp / astar.cpp    # Algoritmo A*
│   │   └── idaStar.hpp / idaStar.cpp# Algoritmo IDA*
│   ├── heuristics/
│   │   ├── heuristic.hpp            # Interface base
│   │   ├── manhattanDistance.hpp    # Manhattan Distance
│   │   ├── misplacedTiles.hpp       # Misplaced Tiles
│   │   └── linearConflict.hpp       # Linear Conflict (bônus)
│   └── utils/
│       ├── timer.hpp                # Cronômetro de alta resolução
│       └── statistics.hpp           # Métricas e tabela comparativa
├── instances/
│   ├── 8puzzle_instances.txt        # 100 instâncias do 8-puzzle
│   └── 15puzzle_instances.txt       # 100 instâncias do 15-puzzle
├── results/
│   ├── 8puzzle_full_results.txt     # Resultados gerados
│   └── comparison_report.md         # Análise comparativa
└── docs/
    ├── DESIGN.md                    # Decisões de projeto
    └── MANUAL.md                    # Manual detalhado
```

---

## Compilação

### Requisitos

- **g++** com suporte a C++17 (TDM-GCC 10+, MinGW ou GCC no Linux/Mac)
- CMake 3.14+ (opcional)

### Windows — compilação direta

Clique duas vezes em `build.bat` ou rode no terminal:

```bat
build.bat
```

### Linux / Mac

```bash
g++ -std=c++17 -O3 -I src \
    src/main.cpp \
    src/puzzle/state.cpp \
    src/algorithms/astar.cpp \
    src/algorithms/idaStar.cpp \
    -o puzzle_solver
```

### Usando CMake

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

---

## Uso

```
puzzle_solver.exe <arquivo> <tamanho> [opções]
```

| Argumento         | Descrição                                                          |
|-------------------|--------------------------------------------------------------------|
| `<arquivo>`       | Caminho para o `.txt` com as instâncias                            |
| `<tamanho>`       | `3` para 8-puzzle · `4` para 15-puzzle                             |
| `--algorithm A`   | Algoritmo: `astar` · `idastar` · `both` (padrão: `both`)           |
| `--heuristic H`   | Heurística: `manhattan` · `misplaced` · `linear` · `all` (padrão: `all`) |
| `--first N`       | Processa apenas as primeiras N instâncias                         |
| `--only ID`       | Processa apenas a instância de número ID                          |
| `--id-offset N`   | Soma N ao id de cada instância (padrão: `0`); útil em [execução paralela](#execução-paralela-do-15-puzzle) por pedaços |
| `--timeout MS`    | Tempo máximo por algoritmo em ms (padrão: `30000`; `0` = sem limite)|
| `--step`          | Modo passo-a-passo interativo após a primeira solução encontrada  |
| `--verbose`       | Exibe a sequência completa de movimentos                          |

> Sem `--algorithm`/`--heuristic`, o programa roda as **6 combinações** (A*/IDA* × Manhattan/Misplaced/Linear). Use os flags para isolar uma única execução — p.ex. rodar **só o A\*** com **só** a Manhattan.

---

## Exemplos

### Resolver todas as 100 instâncias do 8-puzzle

```bat
puzzle_solver.exe instances\8puzzle_instances.txt 3
```

### Resolver apenas a instância 10

```bat
puzzle_solver.exe instances\8puzzle_instances.txt 3 --only 10
```

### Ver a solução passo a passo

```bat
puzzle_solver.exe instances\8puzzle_instances.txt 3 --only 5 --step
```

O programa exibe cada movimento e aguarda `Enter` para avançar.

### Primeiras 3 instâncias do 15-puzzle com timeout de 2 minutos

```bat
puzzle_solver.exe instances\15puzzle_instances.txt 4 --first 3 --timeout 120000
```

### Rodar apenas o A* com apenas a heurística Manhattan

```bat
puzzle_solver.exe instances\8puzzle_instances.txt 3 --algorithm astar --heuristic manhattan
```

### 15-puzzle: apenas IDA* + Linear Conflict, sem limite de tempo

```bat
puzzle_solver.exe instances\15puzzle_instances.txt 4 --only 1 --algorithm idastar --heuristic linear --timeout 0
```

Para o 15-puzzle, esta é a configuração recomendada: o **A\*** tende a estourar a memória nas instâncias profundas; o **IDA\*** com **Linear Conflict** é quem resolve em tempo/memória práticos.

### Salvar resultados em arquivo

```bat
puzzle_solver.exe instances\8puzzle_instances.txt 3 > results\saida.txt
```

---

## Execução paralela do 15-puzzle

Rodar as 100 instâncias do 15-puzzle em sequência é lento. A pasta
[`results/15puzzle_parallel/`](results/15puzzle_parallel/) traz scripts que
dividem o conjunto em pedaços e os resolvem em **janelas paralelas**, mantendo a
numeração global das instâncias (`#1..#100`) graças à flag `--id-offset`.

A partir de `results/15puzzle_parallel/`:

```powershell
.\split_15.ps1        # divide em chunks/chunk_01..05.txt (20 instâncias cada)
.\run_parallel.ps1    # abre 5 janelas: IDA* + Linear Conflict, sem timeout
.\merge.ps1           # consolida out/out_01..05.txt -> 15puzzle_full_results.txt
```

Cada janela usa `--id-offset 20·(k−1)`, então o pedaço `k` numera suas saídas no
intervalo global correto (ex.: `chunk_03` → instâncias `#41..#60`). Detalhes e
opções (`-ChunkSize`, `-Heuristic`, `-Timeout`) no
[README da pasta](results/15puzzle_parallel/README.md).

---

## Formato do Arquivo de Instâncias

Cada linha contém os valores do tabuleiro separados por espaços. O `0` representa a casela vazia.

**8-puzzle** (3×3 = 9 números por linha):
```
5 6 2 7 1 8 3 4 0
5 3 2 8 7 1 4 0 6
1 0 7 5 2 4 3 8 6
```

**15-puzzle** (4×4 = 16 números por linha):
```
14 13 15 7 11 12 9 5 6 0 2 1 4 8 10 3
13 5 4 10 9 12 8 14 2 3 7 1 0 15 11 6
```

Linhas vazias e linhas iniciando com `#` são ignoradas.

### Estado objetivo de cada puzzle

A convenção do objetivo difere entre os dois tabuleiros (por isso a regra de solvabilidade também difere):

- **8-puzzle** — vazio no fim: `1 2 3 / 4 5 6 / 7 8 _`
- **15-puzzle** — vazio no início (convenção do benchmark de Korf): `_ 1 2 3 / 4 5 6 7 / 8 9 10 11 / 12 13 14 15`

As 100 instâncias de 15-puzzle do arquivo são exatamente as do benchmark de Korf e pertencem à classe solucionável para esse objetivo.

---

## Exemplo de Saída

```
======================================================================
Instancia #1  (8-Puzzle)
----------------------------------------------------------------------
Estado inicial:
   5  6  2
   7  1  8
   3  4  _
Estado objetivo:
   1  2  3
   4  5  6
   7  8  _
----------------------------------------------------------------------
>>> A* com Manhattan Distance
  Algoritmo     : A* + Manhattan
  Solucao       : UULDLDRULURDRULDLDRR
  Custo         : 20 movimentos
  Nos expandidos: 262
  Nos gerados   : 702
  Mem pico (KB) : 14
  Tempo         : 0.000 ms
  Fator b*      : 1.212
----------------------------------------------------------------------
>>> IDA* com Manhattan Distance
  Algoritmo     : IDA* + Manhattan
  Solucao       : UULDLDRULURDRULDLDRR
  Custo         : 20 movimentos
  Nos expandidos: 144
  Nos gerados   : 239
  Iteracoes     : 3
  Tempo         : 0.000 ms
  Fator b*      : 1.166
```

### Legenda dos movimentos

| Letra | Significado                        |
|-------|------------------------------------|
| `U`   | Casela vazia move para **cima**    |
| `D`   | Casela vazia move para **baixo**   |
| `L`   | Casela vazia move para **esquerda**|
| `R`   | Casela vazia move para **direita** |

### Legenda das métricas

| Campo            | Descrição                                                        |
|------------------|------------------------------------------------------------------|
| Custo            | Número de movimentos da solução ótima                           |
| Nós expandidos   | Estados processados (retirados da fila)                         |
| Nós gerados      | Sucessores criados (inclui descartados)                         |
| Iterações (IDA*) | Número de limiares f testados                                   |
| Mem pico (A*)    | Estimativa da memória máxima usada pela fronteira               |
| Tempo            | Tempo de execução em milissegundos                              |
| Fator b\*        | Fator de ramificação efetivo — próximo de 1 indica boa heurística |

---

## Algoritmos e Heurísticas

### A* (A-Star)
Busca por melhor-primeiro com `f(n) = g(n) + h(n)`. Mantém todos os nós na memória (fronteira + fechados). Garante solução ótima se `h` for admissível.

### IDA* (Iterative Deepening A*)
DFS com limite iterativo no valor de `f`. Usa apenas O(d) de memória (somente o caminho atual). Garante solução ótima com `h` admissível, ao custo de re-explorar nós entre iterações.

### Heurísticas

| Heurística      | Descrição                                         | Qualidade   |
|-----------------|---------------------------------------------------|-------------|
| Misplaced Tiles | Contagem de peças fora do lugar                   | Fraca       |
| Manhattan       | Soma das distâncias bloco a bloco de cada peça    | Boa         |
| Linear Conflict | Manhattan + 2 × conflitos lineares por linha/coluna| Melhor (bônus)|

Relação de dominância: `Linear Conflict ≥ Manhattan ≥ Misplaced Tiles`

---

## Limitações

- **15-puzzle difícil**: instâncias com solução ótima acima de ~45 movimentos podem estourar o timeout mesmo com Manhattan ou Linear Conflict. Para resolver 15-puzzle em tempo prático, são necessárias *Pattern Databases* (não implementadas).
- **Memória (A\*)**: para problemas profundos, A* pode consumir centenas de MB de RAM.
