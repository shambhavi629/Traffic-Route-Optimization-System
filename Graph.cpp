#include "Graph.h"
#include <cstdlib>

int Graph::addNode(double x, double y) {
    int id = (int)nodes.size();
    Node n;
    n.id = id;
    n.x = x;
    n.y = y;
    nodes.push_back(n);
    std::vector<Edge> empty;
    adj.push_back(empty);
    return id;
}

void Graph::addEdge(int u, int v, double weight, bool bidirectional) {
    if (!validId(u) || !validId(v) || u == v) return;

    double mult = traffic.multiplier();

    Edge e1;
    e1.to = v;
    e1.baseWeight = weight;
    e1.trafficMult = mult;
    adj[u].push_back(e1);

    if (bidirectional) {
        Edge e2;
        e2.to = u;
        e2.baseWeight = weight;
        e2.trafficMult = mult;
        adj[v].push_back(e2);
    }
}

int Graph::edgeCount() const {
    int total = 0;
    for (int i = 0; i < (int)adj.size(); i++)
        total += (int)adj[i].size();
    return total / 2;
}

void Graph::applyTraffic() {
    double mult = traffic.multiplier();
    for (int i = 0; i < (int)adj.size(); i++) {
        for (int j = 0; j < (int)adj[i].size(); j++) {
            adj[i][j].trafficMult = mult;
        }
    }
}

Graph CityGenerator::buildGrid(int rows, int cols, double cellSize, double extraEdgeFraction, unsigned seed) {
    Graph g;
    srand(seed);

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            double x = c * cellSize;
            double y = r * cellSize;
            g.addNode(x, y);
        }
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int u = r * cols + c;

            if (c + 1 < cols) {
                int v = r * cols + (c + 1);
                double factor = 0.75 + (rand() % 5000) / 10000.0;
                g.addEdge(u, v, g.euclidean(u, v) * factor);
            }

            if (r + 1 < rows) {
                int v = (r + 1) * cols + c;
                double factor = 0.75 + (rand() % 5000) / 10000.0;
                g.addEdge(u, v, g.euclidean(u, v) * factor);
            }
        }
    }

    int totalNodes = rows * cols;
    int extraCount = (int)(totalNodes * extraEdgeFraction);
    int added = 0;
    int attempts = 0;

    while (added < extraCount && attempts < extraCount * 20) {
        attempts++;
        int u = rand() % totalNodes;
        int v = rand() % totalNodes;
        if (u == v) continue;

        bool exists = false;
        for (int k = 0; k < (int)g.adj[u].size(); k++) {
            if (g.adj[u][k].to == v) {
                exists = true;
                break;
            }
        }
        if (exists) continue;

        double factor = 0.75 + (rand() % 5000) / 10000.0;
        g.addEdge(u, v, g.euclidean(u, v) * factor);
        added++;
    }

    return g;
}
