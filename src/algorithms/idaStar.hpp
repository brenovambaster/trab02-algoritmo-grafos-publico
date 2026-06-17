#pragma once

#include "searchAlgorithm.hpp"
#include "../utils/timer.hpp"
#include <vector>
#include <limits>

class IDAStarSolver : public SearchAlgorithm {
public:
    explicit IDAStarSolver(double timeoutMs = 0.0) : timeoutMs_(timeoutMs) {}

    SearchResult solve(const PuzzleState& initial, const Heuristic& heuristic) override;
    std::string name() const override { return "IDA*"; }

private:
    double timeoutMs_;

    static constexpr int INF = std::numeric_limits<int>::max() / 2;

    struct SearchContext {
        const Heuristic& heuristic;
        long long& nodesExpanded;
        long long& nodesGenerated;
        std::vector<char>& path;
        bool timedOut;
        const Timer& timer;
        double timeoutMs;
    };

    // Returns INF if no solution found, -1 if timed out, otherwise next threshold
    int search(
        const PuzzleState& node,
        int g,
        int threshold,
        char lastMove,
        SearchContext& ctx,
        std::vector<char>& currentPath
    );
};
