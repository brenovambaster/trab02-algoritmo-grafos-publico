#pragma once

#include "heuristic.hpp"

class MisplacedTiles : public Heuristic {
public:
    int evaluate(const PuzzleState& state) const override {
        int count = 0;
        int n = state.totalTiles();

        for (int i = 0; i < n; i++) {
            uint8_t tile = state[i];
            // Conta pecas (nao o vazio) fora da sua posicao objetivo.
            if (tile != 0 && tile != static_cast<uint8_t>(state.goalTileAt(i)))
                count++;
        }

        return count;
    }

    std::string name() const override { return "Misplaced"; }
};
