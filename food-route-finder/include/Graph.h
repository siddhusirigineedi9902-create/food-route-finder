#pragma once
#include <unordered_map>
#include <vector>

struct Edge {
    int to;
    double km;
};

// Road map stored as an adjacency list.
class Graph {
public:
    void addRoad(int from, int to, double km);  // two-way road
    bool hasLocation(int id) const;
    const std::vector<Edge>& neighbours(int id) const;

private:
    std::unordered_map<int, std::vector<Edge>> adj_;
};
