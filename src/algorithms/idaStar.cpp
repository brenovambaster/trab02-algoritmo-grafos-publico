#include "idaStar.hpp"
#include <algorithm>

SearchResult IDAStarSolver::solve(const PuzzleState& initial, const Heuristic& heuristic) {
    SearchResult result;
    result.algorithmName = "IDA*";
    result.heuristicName = heuristic.name();

    Timer timer;

    if (initial.isGoal()) {
        result.found = true;
        result.cost = 0;
        result.executionTimeMs = timer.elapsed();
        return result;
    }

    if (!initial.isSolvable()) {
        result.executionTimeMs = timer.elapsed();
        return result;
    }

    int threshold = heuristic.evaluate(initial);
    std::vector<char> currentPath;
    currentPath.reserve(100);

    SearchContext ctx{
        heuristic,
        result.nodesExpanded,
        result.nodesGenerated,
        result.path,
        false,
        timer,
        timeoutMs_
    };

    while (true) {
        result.iterations++;
        currentPath.clear();

        int t = search(initial, 0, threshold, 0, ctx, currentPath);

        if (ctx.timedOut) break;

        if (t == 0) {
            // Found (sentinel: 0 means goal)
            result.found = true;
            result.cost = static_cast<int>(result.path.size());
            break;
        }

        if (t == INF) break; // No solution

        threshold = t;
    }

    result.peakMemory = static_cast<long long>(result.path.size()) *
                        static_cast<long long>(sizeof(PuzzleState) + 16);
    result.executionTimeMs = timer.elapsed();
    return result;
}

int IDAStarSolver::search(
    const PuzzleState& node,
    int g,
    int threshold,
    char lastMove,
    SearchContext& ctx,
    std::vector<char>& currentPath)
{
    if (ctx.timedOut) return INF;
    if (ctx.timeoutMs > 0 && ctx.timer.elapsed() > ctx.timeoutMs) {
        ctx.timedOut = true;
        return INF;
    }

    int h = ctx.heuristic.evaluate(node);
    int f = g + h;

    if (f > threshold) return f;

    if (node.isGoal()) {
        ctx.path = currentPath;
        return 0; // sentinel: goal found
    }

    ctx.nodesExpanded++;

    // Opposite move lookup to avoid going back immediately
    auto opposite = [](char m) -> char {
        switch (m) {
            case 'U': return 'D';
            case 'D': return 'U';
            case 'L': return 'R';
            case 'R': return 'L';
            default:  return 0;
        }
    };

    int minF = INF;

    for (auto& [succ, move] : node.getSuccessorsWithMoves()) {
        // Prune immediate reversal
        if (move == opposite(lastMove)) continue;

        ctx.nodesGenerated++;
        currentPath.push_back(move);

        int t = search(succ, g + 1, threshold, move, ctx, currentPath);

        if (t == 0) return 0;     // goal found
        if (ctx.timedOut) return INF;
        if (t < minF) minF = t;

        currentPath.pop_back();
    }

    return minF;
}
