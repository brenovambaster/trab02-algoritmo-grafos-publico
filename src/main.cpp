#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>

#include "puzzle/state.hpp"
#include "puzzle/puzzleFactory.hpp"
#include "algorithms/astar.hpp"
#include "algorithms/idaStar.hpp"
#include "heuristics/manhattanDistance.hpp"
#include "heuristics/misplacedTiles.hpp"
#include "heuristics/linearConflict.hpp"
#include "utils/statistics.hpp"

// ─── selecao de algoritmo / heuristica ───────────────────────────────────────

struct HeuristicChoice {
    Heuristic* heuristic;
    std::string label;   // texto exibido no cabecalho (">>> A* com <label>")
    std::string key;     // chave aceita na CLI (manhattan/misplaced/linear)
};

// ─── helpers ────────────────────────────────────────────────────────────────

static void printSeparator(char c = '=', int w = 70) {
    std::cout << std::string(w, c) << '\n';
}

static void printHeader(int id, int puzzleSize, const PuzzleState& state) {
    printSeparator();
    std::cout << "Instancia #" << id
              << "  (" << (puzzleSize == 3 ? "8" : "15") << "-Puzzle)\n";
    printSeparator('-');
    std::cout << "Estado inicial:\n" << state.toGrid();
    std::cout << "Estado objetivo:\n" << PuzzleFactory::createGoal(puzzleSize).toGrid();
}

static void printResult(const SearchResult& r) {
    std::cout << "  Algoritmo     : " << r.algorithmName
              << " + " << r.heuristicName << "\n";

    if (!r.found) {
        std::cout << "  Resultado     : SEM SOLUCAO (timeout ou insolvavel)\n";
    } else {
        std::cout << "  Solucao       : ";
        for (char m : r.path) std::cout << m;
        std::cout << "\n  Custo         : " << r.cost << " movimentos\n";
    }

    std::cout << "  Nos expandidos: " << r.nodesExpanded << "\n"
              << "  Nos gerados   : " << r.nodesGenerated << "\n";

    if (r.algorithmName == "IDA*")
        std::cout << "  Iteracoes     : " << r.iterations << "\n";
    else
        std::cout << "  Mem pico (KB) : " << r.peakMemory / 1024 << "\n";

    std::cout << std::fixed << std::setprecision(3)
              << "  Tempo         : " << r.executionTimeMs << " ms\n";

    if (r.found && r.cost > 0) {
        double bstar = Statistics::effectiveBranchingFactor(r.nodesExpanded, r.cost);
        std::cout << std::fixed << std::setprecision(3)
                  << "  Fator b*      : " << bstar << "\n";
    }
}

// ─── step-by-step mode ──────────────────────────────────────────────────────

static void stepByStep(const PuzzleState& initial, const std::vector<char>& path) {
    std::cout << "\n=== MODO PASSO-A-PASSO ===\n";
    std::cout << "Estado inicial:\n" << initial.toGrid();

    PuzzleState state = initial;
    for (size_t i = 0; i < path.size(); i++) {
        char move = path[i];
        // Find the successor that corresponds to this move
        for (auto& [succ, m] : state.getSuccessorsWithMoves()) {
            if (m == move) {
                state = succ;
                break;
            }
        }
        std::cout << "\nPasso " << (i + 1) << " - Mover: " << move << "\n";
        std::cout << state.toGrid();

        if (i < path.size() - 1) {
            std::cout << "[Pressione Enter para continuar...]";
            std::cin.get();
        }
    }
    std::cout << "\n[OBJETIVO ALCANCADO]\n";
}

// ─── batch run ───────────────────────────────────────────────────────────────

static void runBatch(
    const std::vector<PuzzleInstance>& instances,
    int puzzleSize,
    bool stepMode,
    bool verbose,
    const std::vector<SearchAlgorithm*>& algorithms,
    const std::vector<HeuristicChoice>& heuristics)
{
    std::vector<int>          ids;
    std::vector<SearchResult> astarManhattan;
    std::vector<SearchResult> idastrManhattan;

    for (const auto& inst : instances) {
        printHeader(inst.id, puzzleSize, inst.state);

        if (!inst.state.isSolvable()) {
            std::cout << "  [AVISO] Instancia insolvavel — pulando.\n";
            printSeparator();
            continue;
        }

        // Resolve cada combinacao (algoritmo x heuristica) selecionada.
        // A ordem externa por algoritmo e interna por heuristica preserva a
        // saida do modo padrao: A* (Manhattan, Misplaced, LC) e depois IDA*.
        bool stepDone = false;
        for (SearchAlgorithm* algo : algorithms) {
            for (const HeuristicChoice& hc : heuristics) {
                printSeparator('-');
                std::cout << ">>> " << algo->name() << " com " << hc.label << "\n";

                SearchResult r = algo->solve(inst.state, *hc.heuristic);
                printResult(r);

                if (verbose && r.found) {
                    std::cout << "  Movimentos    : ";
                    for (char m : r.path) std::cout << m;
                    std::cout << "\n";
                }

                // Coleta para a tabela comparativa (A* vs IDA* com Manhattan).
                if (hc.key == "manhattan") {
                    if (r.algorithmName == "A*")        astarManhattan.push_back(r);
                    else if (r.algorithmName == "IDA*") idastrManhattan.push_back(r);
                }

                // Modo passo-a-passo: usa a primeira solucao encontrada.
                if (stepMode && !stepDone && r.found) {
                    stepByStep(inst.state, r.path);
                    stepDone = true;
                }
            }
        }

        ids.push_back(inst.id);
        printSeparator();
    }

    // Tabela comparativa: so faz sentido com A* e IDA* ambos usando Manhattan.
    if (!ids.empty() && !astarManhattan.empty() &&
        astarManhattan.size() == idastrManhattan.size()) {
        std::cout << Statistics::comparisonTable(ids, astarManhattan, idastrManhattan);
    }
}

// ─── usage ────────────────────────────────────────────────────────────────

static void printUsage(const char* prog) {
    std::cout
        << "Uso: " << prog << " [OPCOES] <arquivo_instancias> <tamanho>\n"
        << "\n"
        << "  <arquivo_instancias>  Caminho para o .txt com as instancias\n"
        << "  <tamanho>             3 (8-puzzle) ou 4 (15-puzzle)\n"
        << "\n"
        << "OPCOES:\n"
        << "  --algorithm A   Algoritmo: astar | idastar | both   (padrao: both)\n"
        << "  --heuristic H   Heuristica: manhattan | misplaced | linear | all\n"
        << "                  (padrao: all)\n"
        << "  --step          Modo passo-a-passo apos a primeira solucao encontrada\n"
        << "  --verbose       Exibe sequencia de movimentos completa\n"
        << "  --timeout N     Limite de tempo em ms por instancia; 0 = sem limite\n"
        << "                  (padrao: 30000)\n"
        << "  --only N        Resolve apenas a instancia de id N\n"
        << "  --first N       Resolve apenas as primeiras N instancias\n"
        << "  --id-offset N   Soma N ao id de cada instancia (padrao: 0). Util ao\n"
        << "                  rodar pedacos do conjunto em paralelo, p.ex. um\n"
        << "                  arquivo com as instancias 21-40 usa --id-offset 20\n"
        << "  --help          Exibe esta mensagem\n"
        << "\n"
        << "Exemplos:\n"
        << "  " << prog << " instances/15puzzle_instances.txt 4 --only 1 --algorithm idastar --heuristic linear\n"
        << "  " << prog << " instances/8puzzle_instances.txt 3 --algorithm astar --timeout 0\n";
}

// ─── main ────────────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printUsage(argv[0]);
        return 1;
    }

    std::string filename;
    int puzzleSize = 0;
    bool stepMode = false;
    bool verbose = false;
    double timeoutMs = 30000.0;
    int onlyId = -1;
    int firstN = -1;
    int idOffset = 0;               // deslocamento somado aos ids (rodadas paralelas)
    std::string algoSel = "both";   // astar | idastar | both
    std::string heurSel = "all";    // manhattan | misplaced | linear | all

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--help") { printUsage(argv[0]); return 0; }
        else if (arg == "--step")    stepMode = true;
        else if (arg == "--verbose") verbose   = true;
        else if (arg == "--timeout"   && i + 1 < argc) timeoutMs = std::stod(argv[++i]);
        else if (arg == "--only"      && i + 1 < argc) onlyId    = std::stoi(argv[++i]);
        else if (arg == "--first"     && i + 1 < argc) firstN    = std::stoi(argv[++i]);
        else if (arg == "--id-offset" && i + 1 < argc) idOffset  = std::stoi(argv[++i]);
        else if (arg == "--algorithm" && i + 1 < argc) algoSel   = argv[++i];
        else if (arg == "--heuristic" && i + 1 < argc) heurSel   = argv[++i];
        else if (filename.empty())  filename   = arg;
        else if (puzzleSize == 0)   puzzleSize = std::stoi(arg);
    }

    if (filename.empty() || puzzleSize == 0) {
        std::cerr << "Erro: informe arquivo e tamanho (3 ou 4).\n";
        printUsage(argv[0]);
        return 1;
    }

    // Normaliza/valida selecao de algoritmo.
    std::transform(algoSel.begin(), algoSel.end(), algoSel.begin(), ::tolower);
    if (algoSel == "ida") algoSel = "idastar";
    if (algoSel != "astar" && algoSel != "idastar" && algoSel != "both") {
        std::cerr << "Erro: --algorithm deve ser astar, idastar ou both.\n";
        return 1;
    }

    // Normaliza/valida selecao de heuristica.
    std::transform(heurSel.begin(), heurSel.end(), heurSel.begin(), ::tolower);
    if (heurSel == "linearconflict" || heurSel == "lc") heurSel = "linear";
    if (heurSel != "manhattan" && heurSel != "misplaced" &&
        heurSel != "linear" && heurSel != "all") {
        std::cerr << "Erro: --heuristic deve ser manhattan, misplaced, linear ou all.\n";
        return 1;
    }

    // Load instances
    std::vector<PuzzleInstance> instances;
    try {
        instances = PuzzleFactory::loadInstances(filename, puzzleSize);
    } catch (const std::exception& e) {
        std::cerr << "Erro ao carregar instancias: " << e.what() << "\n";
        return 1;
    }

    if (instances.empty()) {
        std::cerr << "Nenhuma instancia valida encontrada em: " << filename << "\n";
        return 1;
    }

    // Desloca os ids quando o arquivo e um pedaco do conjunto original (rodadas
    // paralelas). Com idOffset == 0 (padrao) e um no-op: ids seguem 1..N.
    if (idOffset != 0)
        for (auto& inst : instances) inst.id += idOffset;

    // Filter
    if (onlyId >= 0) {
        auto it = std::find_if(instances.begin(), instances.end(),
            [&](const PuzzleInstance& p){ return p.id == onlyId; });
        if (it == instances.end()) {
            std::cerr << "Instancia #" << onlyId << " nao encontrada.\n";
            return 1;
        }
        instances = {*it};
    } else if (firstN > 0 && firstN < static_cast<int>(instances.size())) {
        instances.resize(firstN);
    }

    // Monta a lista de algoritmos selecionados (A* antes de IDA*).
    AStarSolver   astar(timeoutMs);
    IDAStarSolver idaStar(timeoutMs);
    std::vector<SearchAlgorithm*> algorithms;
    if (algoSel == "astar" || algoSel == "both")   algorithms.push_back(&astar);
    if (algoSel == "idastar" || algoSel == "both") algorithms.push_back(&idaStar);

    // Monta a lista de heuristicas selecionadas (Manhattan, Misplaced, LC).
    ManhattanDistance manhattan;
    MisplacedTiles    misplaced;
    LinearConflict    linearConflict;
    std::vector<HeuristicChoice> heuristics;
    if (heurSel == "manhattan" || heurSel == "all")
        heuristics.push_back({&manhattan, "Manhattan Distance", "manhattan"});
    if (heurSel == "misplaced" || heurSel == "all")
        heuristics.push_back({&misplaced, "Misplaced Tiles", "misplaced"});
    if (heurSel == "linear" || heurSel == "all")
        heuristics.push_back({&linearConflict, "Linear Conflict", "linear"});

    std::cout << "Puzzle Solver — " << (puzzleSize == 3 ? "8" : "15") << "-Puzzle\n"
              << "Arquivo: " << filename << "  |  "
              << instances.size() << " instancias  |  "
              << "Algoritmo: " << algoSel << "  |  Heuristica: " << heurSel << "  |  "
              << "Timeout: " << timeoutMs << " ms\n";

    runBatch(instances, puzzleSize, stepMode, verbose, algorithms, heuristics);

    return 0;
}
