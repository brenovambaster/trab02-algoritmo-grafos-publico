#pragma once

#include <array>
#include <vector>
#include <string>
#include <cstdint>
#include <functional>

class PuzzleState {
public:
    static constexpr int MAX_TILES = 16;

    explicit PuzzleState(int size = 3);
    PuzzleState(int size, const std::vector<int>& tiles);

    PuzzleState(const PuzzleState&) = default;
    PuzzleState(PuzzleState&&) = default;
    PuzzleState& operator=(const PuzzleState&) = default;
    PuzzleState& operator=(PuzzleState&&) = default;

    uint8_t operator[](int idx) const { return tiles_[idx]; }
    uint8_t& operator[](int idx) { return tiles_[idx]; }

    bool operator==(const PuzzleState& other) const;
    bool operator!=(const PuzzleState& other) const { return !(*this == other); }

    int getSize() const { return size_; }
    int totalTiles() const { return size_ * size_; }
    int findEmpty() const;
    bool isGoal() const;
    bool isSolvable() const;

    // Convencao do objetivo (centralizada aqui para heuristicas e algoritmos):
    //   8-puzzle  (size 3): 1 2 3 4 5 6 7 8 0   -> vazio no fim
    //   15-puzzle (size 4): 0 1 2 ... 15         -> vazio no inicio (benchmark de Korf)
    int goalIndexOf(int tile) const;   // indice-objetivo de uma peca (tile != 0)
    int goalTileAt(int index) const;   // peca esperada nesse indice (0 = vazio)

    std::vector<PuzzleState> getSuccessors() const;
    std::vector<std::pair<PuzzleState, char>> getSuccessorsWithMoves() const;

    size_t hash() const;
    std::string toString() const;
    std::string toGrid() const;

private:
    std::array<uint8_t, MAX_TILES> tiles_;
    int size_;

    int countInversions() const;
    void swap(int i, int j);
};

struct PuzzleStateHash {
    size_t operator()(const PuzzleState& s) const { return s.hash(); }
};

struct PuzzleStateEqual {
    bool operator()(const PuzzleState& a, const PuzzleState& b) const { return a == b; }
};
