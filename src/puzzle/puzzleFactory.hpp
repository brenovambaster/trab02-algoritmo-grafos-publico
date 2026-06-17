#pragma once

#include "state.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

struct PuzzleInstance {
    int id;
    PuzzleState state;
};

class PuzzleFactory {
public:
    static PuzzleState createGoal(int size) {
        return PuzzleState(size);
    }

    static PuzzleState fromVector(int size, const std::vector<int>& tiles) {
        return PuzzleState(size, tiles);
    }

    static std::vector<PuzzleInstance> loadInstances(const std::string& filename, int size) {
        std::ifstream file(filename);
        if (!file.is_open())
            throw std::runtime_error("Cannot open file: " + filename);

        std::vector<PuzzleInstance> instances;
        std::string line;
        int expected = size * size;
        int autoId = 1;

        while (std::getline(file, line)) {
            // Strip \r for Windows line endings
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty() || line[0] == '#') continue;

            std::istringstream iss(line);
            std::vector<int> tiles;
            int val;
            while (iss >> val)
                tiles.push_back(val);

            if (static_cast<int>(tiles.size()) != expected)
                continue;

            try {
                instances.push_back({autoId++, PuzzleState(size, tiles)});
            } catch (...) {}
        }

        return instances;
    }
};
