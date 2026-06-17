#pragma once

#include <vector>
#include <string>

struct SearchResult {
    bool found = false;
    int cost = -1;
    std::vector<char> path;

    long long nodesExpanded = 0;
    long long nodesGenerated = 0;
    long long peakMemory = 0;
    int iterations = 0;       // IDA* only: number of threshold iterations
    double executionTimeMs = 0.0;

    std::string algorithmName;
    std::string heuristicName;
};
