#pragma once

#include "heuristic.hpp"
#include <cmath>

class ManhattanDistance : public Heuristic {
public:
    int evaluate(const PuzzleState& state) const override {
        int dist = 0;
        int size = state.getSize();

        for (int i = 0; i < size * size; i++) {
            int tile = state[i];
            if (tile == 0) continue;

            int currRow = i / size;
            int currCol = i % size;
            // Posicao objetivo da peca conforme a convencao do tabuleiro.
            int goalIdx = state.goalIndexOf(tile);
            int goalRow = goalIdx / size;
            int goalCol = goalIdx % size;

            dist += std::abs(currRow - goalRow) + std::abs(currCol - goalCol);
        }

        return dist;
    }

    std::string name() const override { return "Manhattan"; }
};
