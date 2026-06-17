# Execução paralela do 15-puzzle

Rodar as **100 instâncias do 15-puzzle** de forma linear é lento. Esta pasta
divide o conjunto em pedaços e executa vários em paralelo, cada um em sua
própria janela de terminal, mantendo a numeração global das instâncias
(`#1..#100`) nas saídas.

## Como funciona

1. **`split_15.ps1`** divide `instances/15puzzle_instances.txt` em
   `chunks/chunk_01.txt … chunk_NN.txt` (**5 instâncias cada, por padrão →
   20 pedaços**). Pedaços menores distribuem melhor os casos difíceis pelos
   núcleos da CPU.
2. **`run_parallel.ps1`** abre uma janela do PowerShell por pedaço. Cada janela
   roda o `puzzle_solver.exe` com `--id-offset` igual a `ChunkSize·(k−1)`, então
   as saídas continuam numeradas `#1..#100`. A saída vai para
   `out/out_NN_<algoritmo>_<heuristica>.txt` (e aparece na janela ao vivo, via
   `Tee-Object`) — **o nome do arquivo já diz qual combinação o gerou**.
3. **`merge.ps1 -Algorithm <a> -Heuristic <h>`** concatena, na ordem, os
   `out_NN_<a>_<h>.txt` **daquela combinação** em
   `15puzzle_full_results_<a>_<h>.txt`. Combinações diferentes podem conviver em
   `out/` sem se misturarem — cada uma tem seu próprio merge.

```
ChunkSize = 5 (padrão) -> 20 janelas:
chunk_01 -> --id-offset  0 -> out_01_idastar_linear.txt   (instâncias  1-  5)
chunk_02 -> --id-offset  5 -> out_02_idastar_linear.txt   (instâncias  6- 10)
chunk_03 -> --id-offset 10 -> out_03_idastar_linear.txt   (instâncias 11- 15)
...
chunk_20 -> --id-offset 95 -> out_20_idastar_linear.txt   (instâncias 96-100)
```

## Uso (3 passos)

A partir desta pasta (`results/15puzzle_parallel/`):

```powershell
# 0. Garanta o executável compilado (uma vez):  ..\..\build.bat

# 1. Dividir as 100 instâncias em 20 pedaços de 5
.\split_15.ps1

# 2. Disparar as 20 janelas em paralelo (IDA* + Linear Conflict, sem timeout)
.\run_parallel.ps1

# 3. Quando TODAS as janelas terminarem, consolidar (mesma combinação)
.\merge.ps1
```

Resultado final: `15puzzle_full_results_idastar_linear.txt`.

## Opções úteis

```powershell
# Menos janelas: pedaços maiores
.\split_15.ps1      -ChunkSize 10
.\run_parallel.ps1  -ChunkSize 10

# Outra combinação (o nome dos out_/merge acompanha automaticamente)
.\split_15.ps1
.\run_parallel.ps1  -Algorithm astar -Heuristic manhattan
.\merge.ps1         -Algorithm astar -Heuristic manhattan
# -> 15puzzle_full_results_astar_manhattan.txt

# Com limite de tempo por instância (2 min)
.\run_parallel.ps1 -Timeout 120000

# Fechar cada janela automaticamente ao terminar
.\run_parallel.ps1 -KeepOpen:$false
```

> Os parâmetros `-ChunkSize` de `split_15.ps1` e `run_parallel.ps1` devem ser
> **iguais** — é o que alinha o `--id-offset` de cada janela.
>
> O `-Algorithm`/`-Heuristic` de `run_parallel.ps1` e `merge.ps1` também devem
> bater — o `merge` só junta os `out_*` daquela combinação. Assim você pode ter
> resultados de combinações diferentes convivendo na pasta `out/` sem se
> misturarem.

## Por que pedaços menores?

Com pedaços grandes (ex.: 20), se as instâncias difíceis do Korf caírem todas no
mesmo pedaço, aquela janela domina o tempo total enquanto as outras terminam
cedo e ficam ociosas — dá a falsa impressão de execução "sequencial". Pedaços de
5 espalham os casos difíceis por mais janelas; numa CPU de 12 núcleos, isso
mantém mais núcleos ocupados por mais tempo e reduz o tempo de parede total.
Dentro de cada janela, porém, as instâncias ainda rodam **uma de cada vez**.

## Observações

- **`--timeout 0`** (padrão aqui) roda até resolver. Se uma instância difícil
  travar uma janela por muito tempo, as outras seguem independentes; basta
  fechar a janela presa, se quiser.
- Ao iniciar, `run_parallel.ps1` **remove os `out_*` da mesma combinação** de
  uma corrida anterior, para não deixar restos quando você muda o `ChunkSize`.
  Saídas de outras combinações **não** são tocadas — podem conviver em `out/`.
- `chunks/`, `out/` e os `15puzzle_full_results_*.txt` são **gerados** e
  ignorados pelo git (`.gitignore` local). Para versionar o resultado final como
  entregável, copie-o para fora ou remova-o do `.gitignore`.
- A flag `--id-offset` é retrocompatível: com o valor padrão `0`, o
  `puzzle_solver` se comporta exatamente como antes.
