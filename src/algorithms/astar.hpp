#pragma once

#include "searchAlgorithm.hpp"
#include "../puzzle/state.hpp"
#include "../utils/timer.hpp"
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <memory>
#include <limits>

class AStarSolver : public SearchAlgorithm {
public:
    // timeoutMs = 0 means no limit
    explicit AStarSolver(double timeoutMs = 0.0) : timeoutMs_(timeoutMs) {}

    SearchResult solve(const PuzzleState& initial, const Heuristic& heuristic) override;
    std::string name() const override { return "A*"; }

private:
    double timeoutMs_;

    struct Node {
        PuzzleState state;
        int g;
        int f;
        char move;           // move that led to this state
        int parentId;        // index in closed list for path reconstruction

        bool operator>(const Node& other) const {
            if (f != other.f) return f > other.f;
            // Tie-break: prefer nodes closer to goal (smaller h = f - g)
            return (f - g) > (other.f - other.g);
        }
    };
};
