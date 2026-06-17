#pragma once

#include "../puzzle/state.hpp"
#include "../heuristics/heuristic.hpp"
#include "searchResult.hpp"
#include <memory>

class SearchAlgorithm {
public:
    virtual ~SearchAlgorithm() = default;

    virtual SearchResult solve(
        const PuzzleState& initial,
        const Heuristic& heuristic
    ) = 0;

    virtual std::string name() const = 0;
};
