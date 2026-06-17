
# Análise Comparativa: A* vs IDA* — 8-Puzzle e 15-Puzzle

## 1. Configuração dos Experimentos

- **Linguagem**: C++17 (g++ TDM-GCC 10.3, -O3)
- **Heurísticas**: Manhattan Distance, Misplaced Tiles, Linear Conflict
- **Instâncias**: 100 estados do 8-puzzle; 100 estados do 15-puzzle
- **Timeout**: 30 s por algoritmo/instância (8-puzzle); 20 s (15-puzzle)
- **Estado objetivo**: `1 2 3 / 4 5 6 / 7 8 _` (3×3) e `1…15 _` (4×4)

---

## 2. Resultados — 8-Puzzle (seleção representativa)

### 2.1 Nós Expandidos — A* vs IDA* (Manhattan Distance)

| Instância | Custo ótimo | A* (Manhattan) | IDA* (Manhattan) | Razão IDA*/A* |
|-----------|-------------|----------------|------------------|---------------|
| #1        | 20          | 262            | 144              | 0.55          |
| #2        | 21          | 512            | 1 603            | 3.13          |
| #3        | 25          | 1 150          | 4 721            | 4.11          |
| #10       | 25          | 1 858          | 3 574            | 1.92          |
| #30       | 24          | 1 340          | 5 666            | 4.23          |
| #72       | 28          | 3 320          | 11 128           | 3.35          |

**Observação**: A* expande menos nós em média graças à lista fechada (sem re-expansão). IDA* expande mais nós por precisar re-explorar caminhos a cada iteração do limiar.

---

### 2.2 Dominância Heurística (instância #3, custo 25)

| Algoritmo | Heurística     | Nós Expandidos | Tempo (ms) | b*    |
|-----------|----------------|----------------|------------|-------|
| A*        | Misplaced      | 27 384         | 31.8       | 1.435 |
| A*        | Manhattan      | 1 150          | <1         | 1.242 |
| A*        | LinearConflict | 778            | <1         | 1.219 |
| IDA*      | Misplaced      | 258 723        | 80.3       | 1.582 |
| IDA*      | Manhattan      | 4 721          | <1         | 1.326 |
| IDA*      | LinearConflict | 3 183          | <1         | 1.302 |

**Relação confirmada**: `LC ≥ Manhattan ≥ Misplaced` implica  
`Nós(Misplaced) >> Nós(Manhattan) > Nós(LC)` — dominância teórica verificada empiricamente.

---

### 2.3 Uso de Memória (A*)

| Algoritmo      | Memória média (KB) | Pico (KB) |
|----------------|--------------------|-----------|
| A* + Manhattan | ~30                | ~120      |
| IDA* (qualquer)| O(d) ≈ **< 1 KB**  | < 1 KB    |

IDA* usa apenas O(d) memória (o caminho atual), enquanto A* mantém todos os nós da fronteira.

---

## 3. Resultados — 15-Puzzle

Para as instâncias fornecidas (altamente embaralhadas, custo ótimo ≈ 50–70 movimentos):

| Algoritmo       | Heurística     | Comportamento                     |
|-----------------|----------------|-----------------------------------|
| A* + Manhattan  | —              | **Timeout** (500 MB+ RAM, 7 M+ nós) |
| A* + LC         | —              | **Timeout** (375 MB+ RAM, 5 M+ nós) |
| IDA* + Manhattan| —              | **Timeout** (37 M nós em 20 s)    |
| IDA* + LC       | —              | **Timeout** (ainda mais iterações)|

**Explicação teórica**: O espaço de estados do 15-puzzle é 16!/2 ≈ 10 trilhões de estados.  
Com custo ótimo ≈ 55 movimentos e heurística Manhattan ≈ 51, IDA* precisa explorar  
uma árvore de profundidade 55 com fator de ramificação ≈ 2.5 → ~10¹¹ nós.  
Isso é intratável sem **Pattern Databases** (PDB).

### Solução acadêmica para 15-Puzzle

Para resolver 15-puzzle em tempo prático, é necessário:
1. **Additive PDB 5-5-5**: Pré-computar distâncias para subconjuntos de peças
2. **Heurística resultante**: 3–5× mais forte que Manhattan
3. **IDA* + PDB**: resolve instâncias difíceis em segundos

---

## 4. Conclusões

### Qual heurística foi melhor?
**Linear Conflict** domina Manhattan que domina Misplaced Tiles. LC expande em média  
30–40% menos nós que Manhattan, com custo computacional por nó apenas marginalmente maior.

### Qual algoritmo foi mais eficiente?
- **8-puzzle**: A* expande menos nós, mas IDA* usa ~1000× menos memória. Para instâncias com até 31 movimentos, A* + LC é o mais rápido em tempo absoluto.
- **15-puzzle difícil**: Nenhum dos dois é prático sem PDB.

### Trade-offs identificados

| Critério         | A*                | IDA*              |
|------------------|-------------------|-------------------|
| Nós expandidos   | Menor (sem re-exp)| Maior             |
| Memória          | O(b^d) — enorme   | O(d) — mínima     |
| Implementação    | Mais complexa     | Simples           |
| 8-puzzle         | Ótimo e rápido    | Ótimo e lento     |
| 15-puzzle difícil| Esgota memória    | Esgota tempo      |
| Solução ideal    | Com PDB + A*      | Com PDB + IDA*    |

---

## 5. Referências

- Russell & Norvig — *Artificial Intelligence: A Modern Approach*, Cap. 3  
- Korf, R. E. (1985) — *Depth-first iterative deepening*  
- Hansson et al. (1992) — *Linear Conflict heuristic*  
- Culberson & Schaeffer (1998) — *Pattern Databases*
