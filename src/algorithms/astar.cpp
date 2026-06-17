#include "astar.hpp"
#include <algorithm>

SearchResult AStarSolver::solve(const PuzzleState& initial, const Heuristic& heuristic) {
    SearchResult result;
    result.algorithmName = "A*";
    result.heuristicName = heuristic.name();

    Timer timer;

    if (initial.isGoal()) {
        result.found = true;
        result.cost = 0;
        result.nodesExpanded = 0;
        result.executionTimeMs = timer.elapsed();
        return result;
    }

    if (!initial.isSolvable()) {
        result.executionTimeMs = timer.elapsed();
        return result;
    }

    // Closed list: stores all expanded nodes indexed by position
    // Each entry: {state, g, move, parentId}
    struct ClosedEntry {
        PuzzleState state;
        int g;
        char move;
        int parentId;
    };
    std::vector<ClosedEntry> closed;
    closed.reserve(100000);

    // Map: state hash -> best g value seen (in open or closed)
    std::unordered_map<PuzzleState, int, PuzzleStateHash, PuzzleStateEqual> bestG;

    // Min-heap
    struct HeapNode {
        PuzzleState state;
        int g;
        int f;
        char move;
        int parentId;
        bool operator>(const HeapNode& o) const {
            if (f != o.f) return f > o.f;
            return (f - g) > (o.f - o.g);
        }
    };

    std::priority_queue<HeapNode, std::vector<HeapNode>, std::greater<HeapNode>> openSet;

    int initH = heuristic.evaluate(initial);
    openSet.push({initial, 0, initH, 0, -1});
    bestG[initial] = 0;
    result.nodesGenerated = 1;

    long long peakOpen = 1;

    while (!openSet.empty()) {
        if (timeoutMs_ > 0 && timer.elapsed() > timeoutMs_) break;

        HeapNode current = std::move(const_cast<HeapNode&>(openSet.top()));
        openSet.pop();

        // Skip stale entries (lazy deletion)
        auto it = bestG.find(current.state);
        if (it == bestG.end() || current.g > it->second) continue;

        // Check if already in closed
        // We track bestG for open+closed combined, so once popped with best g, expand
        int closedId = static_cast<int>(closed.size());
        closed.push_back({current.state, current.g, current.move, current.parentId});
        result.nodesExpanded++;

        if (current.state.isGoal()) {
            // Reconstruct path
            result.found = true;
            result.cost = current.g;
            std::vector<char> revPath;
            int id = closedId;
            while (closed[id].parentId != -1) {
                revPath.push_back(closed[id].move);
                id = closed[id].parentId;
            }
            std::reverse(revPath.begin(), revPath.end());
            result.path = std::move(revPath);
            break;
        }

        for (auto& [succ, move] : current.state.getSuccessorsWithMoves()) {
            result.nodesGenerated++;
            int tentG = current.g + 1;
            int h = heuristic.evaluate(succ);
            int f = tentG + h;

            auto it2 = bestG.find(succ);
            if (it2 == bestG.end() || tentG < it2->second) {
                bestG[succ] = tentG;
                openSet.push({succ, tentG, f, move, closedId});
                long long sz = static_cast<long long>(openSet.size());
                if (sz > peakOpen) peakOpen = sz;
            }
        }
    }

    result.peakMemory = (peakOpen + static_cast<long long>(closed.size())) *
                        static_cast<long long>(sizeof(PuzzleState) + 16);
    result.executionTimeMs = timer.elapsed();
    return result;
}
