#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "Graph.h"
#include "Algorithms.h"

struct BenchmarkResult {
    int src, dst;
    PathResult dijkstraResult;
    PathResult biDijkResult;
};

BenchmarkResult runComparison(const Graph& g, int src, int dst);
void printComparison(const BenchmarkResult& br, const Graph& g);

#endif
