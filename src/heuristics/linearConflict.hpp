#pragma once

#include "heuristic.hpp"
#include <cmath>

// Linear Conflict: Manhattan + 2 * number of linear conflicts
// A linear conflict occurs when two tiles tj and tk are both in their goal row
// (or column) but in reverse relative order.
class LinearConflict : public Heuristic {
public:
    int evaluate(const PuzzleState& state) const override {
        int size = state.getSize();
        int manhattan = computeManhattan(state, size);
        int conflicts = 0;

        // Row conflicts
        for (int row = 0; row < size; row++) {
            for (int i = 0; i < size - 1; i++) {
                int ti = state[row * size + i];
                if (ti == 0) continue;
                int goalRowTi = state.goalIndexOf(ti) / size;
                if (goalRowTi != row) continue;

                for (int j = i + 1; j < size; j++) {
                    int tj = state[row * size + j];
                    if (tj == 0) continue;
                    int goalRowTj = state.goalIndexOf(tj) / size;
                    if (goalRowTj != row) continue;

                    // Both in their goal row; check if reversed
                    int goalColTi = state.goalIndexOf(ti) % size;
                    int goalColTj = state.goalIndexOf(tj) % size;
                    if (goalColTi > goalColTj) conflicts++;
                }
            }
        }

        // Column conflicts
        for (int col = 0; col < size; col++) {
            for (int i = 0; i < size - 1; i++) {
                int ti = state[i * size + col];
                if (ti == 0) continue;
                int goalColTi = state.goalIndexOf(ti) % size;
                if (goalColTi != col) continue;

                for (int j = i + 1; j < size; j++) {
                    int tj = state[j * size + col];
                    if (tj == 0) continue;
                    int goalColTj = state.goalIndexOf(tj) % size;
                    if (goalColTj != col) continue;

                    int goalRowTi = state.goalIndexOf(ti) / size;
                    int goalRowTj = state.goalIndexOf(tj) / size;
                    if (goalRowTi > goalRowTj) conflicts++;
                }
            }
        }

        return manhattan + 2 * conflicts;
    }

    std::string name() const override { return "LinearConflict"; }

private:
    static int computeManhattan(const PuzzleState& state, int size) {
        int dist = 0;
        for (int i = 0; i < size * size; i++) {
            int tile = state[i];
            if (tile == 0) continue;
            int goalIdx = state.goalIndexOf(tile);
            dist += std::abs(i / size - goalIdx / size) +
                    std::abs(i % size - goalIdx % size);
        }
        return dist;
    }
};
