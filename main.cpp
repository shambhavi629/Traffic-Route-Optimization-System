#include "Graph.h"
#include "Algorithms.h"
#include "Benchmark.h"

#include <iostream>
#include <string>
using namespace std;

static void printMenu();
static int promptInt(const string& prompt, int lo, int hi);
static void clearInput();

int main() {
    Graph g;
    bool graphLoaded = false;

    cout << "ROUTE OPTIMIZATION ENGINE (Dijkstra vs Bidirectional Dijkstra)\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice = promptInt("Enter choice", 0, 6);

        if (choice == 1) {
            int rows = promptInt("Rows (2-25)", 2, 25);
            int cols = promptInt("Cols (2-25)", 2, 25);
            g = CityGenerator::buildGrid(rows, cols, 100.0, 0.15, 42);
            g.applyTraffic();
            graphLoaded = true;
            cout << "Grid built. Nodes: " << g.nodeCount() << "  Edges: " << g.edgeCount() << "\n";
        }
        else if (choice == 2) {
            if (!graphLoaded) {
                cout << "No graph loaded yet. Use option 1 first.\n";
            } else {
                cout << "Traffic conditions:\n";
                cout << "1. Free Flow\n";
                cout << "2. Light\n";
                cout << "3. Moderate\n";
                cout << "4. Heavy\n";
                cout << "5. Severe\n";
                int tc = promptInt("Choose condition", 1, 5);

                if (tc == 1) g.traffic.condition = TrafficCondition::FREE_FLOW;
                else if (tc == 2) g.traffic.condition = TrafficCondition::LIGHT;
                else if (tc == 3) g.traffic.condition = TrafficCondition::MODERATE;
                else if (tc == 4) g.traffic.condition = TrafficCondition::HEAVY;
                else g.traffic.condition = TrafficCondition::SEVERE;

                g.applyTraffic();
                cout << "Traffic set to: " << g.traffic.name() << "\n";
            }
        }
        else if (choice == 3) {
            if (!graphLoaded) {
                cout << "No graph loaded yet.\n";
            } else {
                cout << "Nodes  : " << g.nodeCount() << "\n";
                cout << "Edges  : " << g.edgeCount() << "\n";
                cout << "Traffic: " << g.traffic.name() << "\n";
            }
        }
        else if (choice == 4) {
            if (g.nodeCount() < 2) {
                cout << "Need at least 2 nodes. Build a grid first.\n";
            } else {
                int src = promptInt("Source Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                int dst = promptInt("Dest Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                PathResult r = dijkstra(g, src, dst);

                if (!r.found) {
                    cout << "No path found.\n";
                } else {
                    cout << "Path Cost : " << r.stats.pathCost << "\n";
                    cout << "Path Length : " << r.stats.pathLength << "\n";
                    cout << "Nodes Explored : " << r.stats.nodesExplored << "\n";
                    cout << "Time (ms) : " << r.stats.execTimeMs << "\n";
                }
            }
        }
        else if (choice == 5) {
            if (g.nodeCount() < 2) {
                cout << "Need at least 2 nodes. Build a grid first.\n";
            } else {
                int src = promptInt("Source Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                int dst = promptInt("Dest Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                PathResult r = biDijkstra(g, src, dst);

                if (!r.found) {
                    cout << "No path found.\n";
                } else {
                    cout << "Path Cost : " << r.stats.pathCost << "\n";
                    cout << "Path Length : " << r.stats.pathLength << "\n";
                    cout << "Nodes Explored : " << r.stats.nodesExplored << "\n";
                    cout << "Time (ms) : " << r.stats.execTimeMs << "\n";
                }
            }
        }
        else if (choice == 6) {
            if (g.nodeCount() < 2) {
                cout << "Need at least 2 nodes. Build a grid first.\n";
            } else {
                int src = promptInt("Source Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                int dst = promptInt("Dest Node ID (0-" + to_string(g.nodeCount() - 1) + ")", 0, g.nodeCount() - 1);
                BenchmarkResult br = runComparison(g, src, dst);
                printComparison(br, g);
            }
        }
        else if (choice == 0) {
            cout << "Goodbye.\n";
            running = false;
        }
    }

    return 0;
}

static void printMenu() {
    cout << "\n";
    cout << "1. Build city grid\n";
    cout << "2. Set traffic condition\n";
    cout << "3. Show graph info\n";
    cout << "4. Run Dijkstra\n";
    cout << "5. Run Bidirectional Dijkstra\n";
    cout << "6. Compare both\n";
    cout << "0. Exit\n";
}

static void clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

static int promptInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt << " [" << lo << "-" << hi << "]: ";
        if (cin >> v && v >= lo && v <= hi) {
            clearInput();
            return v;
        }
        clearInput();
        cout << "Invalid input. Try again.\n";
    }
}
