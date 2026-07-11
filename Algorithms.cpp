#include "Algorithms.h"
#include <vector>
#include <queue>
#include <set>
#include <ctime>
using namespace std;

static const double INF = 1e18;

static vector<int> reconstructPath(vector<int>& prev, int src, int dst) {
    vector<int> path;
    int cur = dst;
    while (cur != -1) {
        path.push_back(cur);
        if (cur == src) break;
        cur = prev[cur];
    }
    if (path.size() == 0 || path[path.size() - 1] != src) {
        vector<int> empty;
        return empty;
    }
    vector<int> result;
    for (int i = (int)path.size() - 1; i >= 0; i--)
        result.push_back(path[i]);
    return result;
}

PathResult dijkstra(const Graph& g, int src, int dst) {
    clock_t startTime = clock();
    PathResult result;

    int n = g.nodeCount();
    vector<double> dist(n, INF);
    vector<int> prev(n, -1);
    set<int> visited;

    dist[src] = 0.0;

    priority_queue<pair<double, int>, vector<pair<double, int> >, greater<pair<double, int> > > pq;
    pq.push(make_pair(0.0, src));

    int exploredCount = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (visited.count(u) > 0) continue;
        visited.insert(u);
        exploredCount++;

        if (u == dst) break;

        for (int k = 0; k < (int)g.adj[u].size(); k++) {
            int v = g.adj[u][k].to;
            double w = g.adj[u][k].effectiveWeight();

            if (visited.count(v) > 0) continue;

            double newDist = dist[u] + w;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                prev[v] = u;
                pq.push(make_pair(newDist, v));
            }
        }
    }

    clock_t endTime = clock();
    result.stats.execTimeMs = (double)(endTime - startTime) / CLOCKS_PER_SEC * 1000.0;
    result.stats.nodesExplored = exploredCount;

    if (dist[dst] >= INF) return result;

    result.found = true;
    result.path = reconstructPath(prev, src, dst);
    result.stats.pathCost = dist[dst];
    result.stats.pathLength = (int)result.path.size() - 1;
    return result;
}

PathResult biDijkstra(const Graph& g, int src, int dst) {
    clock_t startTime = clock();
    PathResult result;

    if (src == dst) {
        result.found = true;
        result.path.push_back(src);
        clock_t endTime = clock();
        result.stats.execTimeMs = (double)(endTime - startTime) / CLOCKS_PER_SEC * 1000.0;
        return result;
    }

    int n = g.nodeCount();
    vector<double> distF(n, INF), distB(n, INF);
    vector<int> prevF(n, -1), prevB(n, -1);
    set<int> visitedF, visitedB;

    distF[src] = 0.0;
    distB[dst] = 0.0;

    priority_queue<pair<double, int>, vector<pair<double, int> >, greater<pair<double, int> > > pqF, pqB;
    pqF.push(make_pair(0.0, src));
    pqB.push(make_pair(0.0, dst));

    int exploredCount = 0;
    double bestCost = INF;
    int meetNode = -1;

    while (!pqF.empty() || !pqB.empty()) {
        double topF = INF;
        double topB = INF;
        if (!pqF.empty()) topF = pqF.top().first;
        if (!pqB.empty()) topB = pqB.top().first;

        if (topF + topB >= bestCost) break;

        if (topF <= topB && !pqF.empty()) {
            int u = pqF.top().second;
            pqF.pop();

            if (visitedF.count(u) > 0) continue;
            visitedF.insert(u);
            exploredCount++;

            for (int k = 0; k < (int)g.adj[u].size(); k++) {
                int v = g.adj[u][k].to;
                double w = g.adj[u][k].effectiveWeight();

                if (visitedF.count(v) == 0) {
                    double newDist = distF[u] + w;
                    if (newDist < distF[v]) {
                        distF[v] = newDist;
                        prevF[v] = u;
                        pqF.push(make_pair(newDist, v));
                    }
                }

                if (distF[v] + distB[v] < bestCost) {
                    bestCost = distF[v] + distB[v];
                    meetNode = v;
                }
            }
        }
        else if (!pqB.empty()) {
            int u = pqB.top().second;
            pqB.pop();

            if (visitedB.count(u) > 0) continue;
            visitedB.insert(u);
            exploredCount++;

            for (int k = 0; k < (int)g.adj[u].size(); k++) {
                int v = g.adj[u][k].to;
                double w = g.adj[u][k].effectiveWeight();

                if (visitedB.count(v) == 0) {
                    double newDist = distB[u] + w;
                    if (newDist < distB[v]) {
                        distB[v] = newDist;
                        prevB[v] = u;
                        pqB.push(make_pair(newDist, v));
                    }
                }

                if (distF[v] + distB[v] < bestCost) {
                    bestCost = distF[v] + distB[v];
                    meetNode = v;
                }
            }
        }
        else {
            break;
        }
    }

    clock_t endTime = clock();
    result.stats.execTimeMs = (double)(endTime - startTime) / CLOCKS_PER_SEC * 1000.0;
    result.stats.nodesExplored = exploredCount;

    if (bestCost >= INF || meetNode == -1) return result;

    vector<int> forwardPart;
    int cur = meetNode;
    while (cur != -1) {
        forwardPart.push_back(cur);
        if (cur == src) break;
        cur = prevF[cur];
    }
    if (forwardPart.size() == 0 || forwardPart[forwardPart.size() - 1] != src) return result;

    vector<int> forwardPath;
    for (int i = (int)forwardPart.size() - 1; i >= 0; i--)
        forwardPath.push_back(forwardPart[i]);

    vector<int> backwardPart;
    cur = meetNode;
    int safety = n + 1;
    while (cur != dst && safety > 0) {
        int next = prevB[cur];
        if (next == -1) break;
        backwardPart.push_back(next);
        cur = next;
        safety--;
    }
    if (backwardPart.size() == 0 || backwardPart[backwardPart.size() - 1] != dst) return result;

    vector<int> fullPath = forwardPath;
    for (int i = 0; i < (int)backwardPart.size(); i++)
        fullPath.push_back(backwardPart[i]);

    result.found = true;
    result.path = fullPath;
    result.stats.pathCost = bestCost;
    result.stats.pathLength = (int)fullPath.size() - 1;
    return result;
}
