#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include "Graph.h"
#include <vector>

struct AlgoStats {
    int nodesExplored = 0;
    int pathLength = 0;
    double pathCost = 0.0;
    double execTimeMs = 0.0;
};

struct PathResult {
    bool found = false;
    std::vector<int> path;
    AlgoStats stats;
};

PathResult dijkstra(const Graph& g, int src, int dst);
PathResult biDijkstra(const Graph& g, int src, int dst);

#endif
