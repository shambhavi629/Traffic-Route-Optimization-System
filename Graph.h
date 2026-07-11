#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <string>
#include <cmath>

struct Node {
    int id;
    double x, y;
};

struct Edge {
    int to;
    double baseWeight;
    double trafficMult;

    double effectiveWeight() const {
        return baseWeight * trafficMult;
    }
};

enum class TrafficCondition {
    FREE_FLOW,
    LIGHT,
    MODERATE,
    HEAVY,
    SEVERE
};

struct TrafficModel {
    TrafficCondition condition = TrafficCondition::FREE_FLOW;

    double multiplier() const {
        if (condition == TrafficCondition::FREE_FLOW) return 1.0;
        if (condition == TrafficCondition::LIGHT) return 1.3;
        if (condition == TrafficCondition::MODERATE) return 1.7;
        if (condition == TrafficCondition::HEAVY) return 2.4;
        return 3.5;
    }

    std::string name() const {
        if (condition == TrafficCondition::FREE_FLOW) return "Free Flow";
        if (condition == TrafficCondition::LIGHT) return "Light";
        if (condition == TrafficCondition::MODERATE) return "Moderate";
        if (condition == TrafficCondition::HEAVY) return "Heavy";
        return "Severe";
    }
};

class Graph {
public:
    std::vector<Node> nodes;
    std::vector<std::vector<Edge> > adj;
    TrafficModel traffic;

    int addNode(double x, double y);
    void addEdge(int u, int v, double weight, bool bidirectional = true);

    int nodeCount() const { return (int)nodes.size(); }
    int edgeCount() const;
    bool validId(int id) const { return id >= 0 && id < nodeCount(); }

    double euclidean(int u, int v) const {
        double dx = nodes[u].x - nodes[v].x;
        double dy = nodes[u].y - nodes[v].y;
        return sqrt(dx * dx + dy * dy);
    }

    void applyTraffic();
};

class CityGenerator {
public:
    static Graph buildGrid(int rows, int cols, double cellSize = 100.0, double extraEdgeFraction = 0.15, unsigned seed = 7);
};

#endif
