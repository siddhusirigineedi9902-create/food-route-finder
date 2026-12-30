#pragma once
#include <vector>

#include "Graph.h"

struct Route {
    bool found = false;
    double km = 0;
    std::vector<int> path;  // location ids from start to end
};

Route shortestRoute(const Graph& graph, int src, int dest);
