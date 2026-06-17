#include "state.hpp"
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <iomanip>

PuzzleState::PuzzleState(int size) : size_(size) {
    if (size != 3 && size != 4)
        throw std::invalid_argument("Size must be 3 or 4");
    tiles_.fill(0);
    // Constroi o estado objetivo conforme a convencao do tabuleiro.
    for (int i = 0; i < size_ * size_; i++)
        tiles_[i] = static_cast<uint8_t>(goalTileAt(i));
}

int PuzzleState::goalIndexOf(int tile) const {
    // 15-puzzle: peca t no indice t (vazio no indice 0).
    // 8-puzzle : peca t no indice t-1 (vazio no ultimo indice).
    return (size_ == 4) ? tile : tile - 1;
}

int PuzzleState::goalTileAt(int index) const {
    if (size_ == 4)
        return index;                                  // 0 1 2 ... 15
    return (index < size_ * size_ - 1) ? index + 1 : 0; // 1 2 ... 8 0
}

PuzzleState::PuzzleState(int size, const std::vector<int>& tiles) : size_(size) {
    if (size != 3 && size != 4)
        throw std::invalid_argument("Size must be 3 or 4");
    if (static_cast<int>(tiles.size()) != size * size)
        throw std::invalid_argument("Wrong number of tiles");
    tiles_.fill(0);
    for (int i = 0; i < size * size; i++)
        tiles_[i] = static_cast<uint8_t>(tiles[i]);
}

bool PuzzleState::operator==(const PuzzleState& other) const {
    if (size_ != other.size_) return false;
    for (int i = 0; i < size_ * size_; i++)
        if (tiles_[i] != other.tiles_[i]) return false;
    return true;
}

int PuzzleState::findEmpty() const {
    for (int i = 0; i < size_ * size_; i++)
        if (tiles_[i] == 0) return i;
    return -1;
}

bool PuzzleState::isGoal() const {
    int n = size_ * size_;
    for (int i = 0; i < n; i++)
        if (tiles_[i] != static_cast<uint8_t>(goalTileAt(i))) return false;
    return true;
}

bool PuzzleState::isSolvable() const {
    // Um estado e solucionavel sse tem a mesma paridade do objetivo.
    // O numero de inversoes conta pares de pecas (ignorando o vazio) fora de ordem.
    int inv = countInversions();
    if (size_ % 2 == 1) {
        // 8-puzzle, objetivo 1..8 0: movimentos verticais saltam um nº par de
        // pecas, entao a linha do vazio nao altera a paridade. Solucionavel se
        // o nº de inversoes for par (o objetivo tem 0 inversoes).
        return inv % 2 == 0;
    } else {
        // 15-puzzle, objetivo 0 1 .. 15: (inversoes + linha do vazio, de cima)
        // e invariante. O objetivo tem inv=0 e vazio na linha 0 -> invariante par.
        int emptyRow = findEmpty() / size_;
        return (inv + emptyRow) % 2 == 0;
    }
}

int PuzzleState::countInversions() const {
    int count = 0;
    int n = size_ * size_;
    for (int i = 0; i < n - 1; i++) {
        if (tiles_[i] == 0) continue;
        for (int j = i + 1; j < n; j++) {
            if (tiles_[j] == 0) continue;
            if (tiles_[i] > tiles_[j]) count++;
        }
    }
    return count;
}

void PuzzleState::swap(int i, int j) {
    std::swap(tiles_[i], tiles_[j]);
}

std::vector<PuzzleState> PuzzleState::getSuccessors() const {
    auto withMoves = getSuccessorsWithMoves();
    std::vector<PuzzleState> result;
    result.reserve(withMoves.size());
    for (auto& [state, move] : withMoves)
        result.push_back(std::move(state));
    return result;
}

std::vector<std::pair<PuzzleState, char>> PuzzleState::getSuccessorsWithMoves() const {
    std::vector<std::pair<PuzzleState, char>> result;
    int empty = findEmpty();
    int row = empty / size_;
    int col = empty % size_;

    // Up: empty moves up, tile moves down
    if (row > 0) {
        PuzzleState s = *this;
        s.swap(empty, empty - size_);
        result.emplace_back(std::move(s), 'U');
    }
    // Down
    if (row < size_ - 1) {
        PuzzleState s = *this;
        s.swap(empty, empty + size_);
        result.emplace_back(std::move(s), 'D');
    }
    // Left
    if (col > 0) {
        PuzzleState s = *this;
        s.swap(empty, empty - 1);
        result.emplace_back(std::move(s), 'L');
    }
    // Right
    if (col < size_ - 1) {
        PuzzleState s = *this;
        s.swap(empty, empty + 1);
        result.emplace_back(std::move(s), 'R');
    }

    return result;
}

size_t PuzzleState::hash() const {
    // FNV-1a style hash over tiles
    size_t h = 14695981039346656037ULL;
    for (int i = 0; i < size_ * size_; i++) {
        h ^= static_cast<size_t>(tiles_[i]);
        h *= 1099511628211ULL;
    }
    return h;
}

std::string PuzzleState::toString() const {
    std::string s;
    for (int i = 0; i < size_ * size_; i++) {
        s += std::to_string(tiles_[i]);
        if (i < size_ * size_ - 1) s += ' ';
    }
    return s;
}

std::string PuzzleState::toGrid() const {
    std::ostringstream oss;
    int width = (size_ == 4) ? 3 : 2;
    for (int row = 0; row < size_; row++) {
        oss << "  ";
        for (int col = 0; col < size_; col++) {
            int val = tiles_[row * size_ + col];
            if (val == 0)
                oss << std::setw(width) << " _";
            else
                oss << std::setw(width) << val;
            if (col < size_ - 1) oss << ' ';
        }
        oss << '\n';
    }
    return oss.str();
}
