#pragma once

#include "../puzzle/state.hpp"
#include <string>

class Heuristic {
public:
    virtual ~Heuristic() = default;
    virtual int evaluate(const PuzzleState& state) const = 0;
    virtual std::string name() const = 0;
};
