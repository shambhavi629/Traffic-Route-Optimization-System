#include "Benchmark.h"
#include <iostream>
#include <iomanip>
using namespace std;

BenchmarkResult runComparison(const Graph& g, int src, int dst) {
    BenchmarkResult br;
    br.src = src;
    br.dst = dst;
    br.dijkstraResult = dijkstra(g, src, dst);
    br.biDijkResult = biDijkstra(g, src, dst);
    return br;
}

static void printPath(const PathResult& r) {
    if (!r.found) {
        cout << "(no path)";
        return;
    }
    for (int i = 0; i < (int)r.path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << "Node" << r.path[i];
    }
}

void printComparison(const BenchmarkResult& br, const Graph& g) {
    cout << "\nComparison Result\n";
    cout << "Source Node : " << br.src << "\n";
    cout << "Dest Node   : " << br.dst << "\n";
    cout << "Traffic     : " << g.traffic.name() << "\n\n";

    cout << fixed << setprecision(4);
    cout << "Dijkstra Time (ms)   : " << br.dijkstraResult.stats.execTimeMs << "\n";
    cout << "BiDijkstra Time (ms) : " << br.biDijkResult.stats.execTimeMs << "\n\n";

    cout << "Dijkstra Nodes Explored   : " << br.dijkstraResult.stats.nodesExplored << "\n";
    cout << "BiDijkstra Nodes Explored : " << br.biDijkResult.stats.nodesExplored << "\n\n";

    cout << setprecision(2);
    if (br.dijkstraResult.found)
        cout << "Dijkstra Path Cost   : " << br.dijkstraResult.stats.pathCost << "\n";
    else
        cout << "Dijkstra Path Cost   : N/A\n";

    if (br.biDijkResult.found)
        cout << "BiDijkstra Path Cost : " << br.biDijkResult.stats.pathCost << "\n\n";
    else
        cout << "BiDijkstra Path Cost : N/A\n\n";

    cout << "Dijkstra Path   : ";
    printPath(br.dijkstraResult);
    cout << "\n";

    cout << "BiDijkstra Path : ";
    printPath(br.biDijkResult);
    cout << "\n\n";

    if (br.dijkstraResult.found && br.biDijkResult.found) {
        int dExp = br.dijkstraResult.stats.nodesExplored;
        int bExp = br.biDijkResult.stats.nodesExplored;
        double percent = 0.0;
        if (dExp > 0)
            percent = 100.0 * (dExp - bExp) / dExp;
        cout << "BiDijkstra explored " << setprecision(1) << percent << "% fewer nodes than Dijkstra\n";

        double costD = br.dijkstraResult.stats.pathCost;
        double costB = br.biDijkResult.stats.pathCost;
        double diff = costD - costB;
        if (diff < 0) diff = -diff;
        if (diff <= 0.01)
            cout << "Both algorithms agree on the shortest path cost.\n";
        else
            cout << "Path costs do not match, please check the graph weights.\n";
    }
}
