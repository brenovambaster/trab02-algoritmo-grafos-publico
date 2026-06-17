#pragma once

#include "../algorithms/searchResult.hpp"
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

class Statistics {
public:
    static std::string formatResult(
        int instanceId,
        int puzzleSize,
        const std::string& initialGrid,
        const SearchResult& r)
    {
        std::ostringstream oss;
        std::string puzzleName = (puzzleSize == 3) ? "8-Puzzle" : "15-Puzzle";

        oss << "  Algoritmo    : " << r.algorithmName << " + " << r.heuristicName << "\n";

        if (!r.found) {
            oss << "  Resultado     : SEM SOLUCAO (timeout ou insolvavel)\n";
        } else {
            oss << "  Solucao       : ";
            for (char m : r.path) oss << m;
            oss << "\n";
            oss << "  Custo         : " << r.cost << " movimentos\n";
        }

        oss << "  Nos expandidos: " << r.nodesExpanded << "\n";
        oss << "  Nos gerados   : " << r.nodesGenerated << "\n";

        if (r.algorithmName == "IDA*")
            oss << "  Iteracoes     : " << r.iterations << "\n";
        else
            oss << "  Mem pico (B)  : " << r.peakMemory << "\n";

        oss << "  Tempo         : " << std::fixed << std::setprecision(3)
            << r.executionTimeMs << " ms\n";

        if (r.found && r.cost > 0) {
            double bstar = effectiveBranchingFactor(r.nodesExpanded, r.cost);
            oss << "  Fator b*      : " << std::fixed << std::setprecision(3) << bstar << "\n";
        }

        return oss.str();
    }

    // Estimate effective branching factor: solve N ≈ b* + b*^2 + ... + b*^d
    static double effectiveBranchingFactor(long long N, int d) {
        if (d <= 0 || N <= 0) return 1.0;
        // Binary search for b* in [1, 4]
        double lo = 1.0, hi = 4.0;
        for (int iter = 0; iter < 60; iter++) {
            double mid = (lo + hi) / 2.0;
            double sum = 0.0;
            double pw = mid;
            for (int i = 0; i < d; i++) {
                sum += pw;
                pw *= mid;
            }
            if (sum < static_cast<double>(N)) lo = mid;
            else hi = mid;
        }
        return (lo + hi) / 2.0;
    }

    static std::string comparisonTable(
        const std::vector<int>& ids,
        const std::vector<SearchResult>& astarResults,
        const std::vector<SearchResult>& idastrResults)
    {
        std::ostringstream oss;
        oss << "\n===== TABELA COMPARATIVA A* vs IDA* (Manhattan) =====\n";
        oss << std::left
            << std::setw(5)  << "ID"
            << std::setw(8)  << "Custo"
            << std::setw(14) << "A* Nos"
            << std::setw(14) << "IDA* Nos"
            << std::setw(12) << "Razao"
            << std::setw(12) << "A* ms"
            << std::setw(12) << "IDA* ms"
            << "\n";
        oss << std::string(77, '-') << "\n";

        for (size_t i = 0; i < ids.size(); i++) {
            const auto& a = astarResults[i];
            const auto& b = idastrResults[i];
            double ratio = (a.nodesExpanded > 0)
                ? static_cast<double>(b.nodesExpanded) / a.nodesExpanded
                : 0.0;

            oss << std::setw(5)  << ids[i]
                << std::setw(8)  << a.cost
                << std::setw(14) << a.nodesExpanded
                << std::setw(14) << b.nodesExpanded
                << std::setw(12) << std::fixed << std::setprecision(2) << ratio
                << std::setw(12) << std::fixed << std::setprecision(1) << a.executionTimeMs
                << std::setw(12) << std::fixed << std::setprecision(1) << b.executionTimeMs
                << "\n";
        }

        return oss.str();
    }
};
