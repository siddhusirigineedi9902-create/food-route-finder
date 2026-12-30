#include <cmath>
#include <iostream>
#include <vector>

#include "Dijkstra.h"

int failures = 0;

void check(bool ok, const char* name) {
    std::cout << (ok ? "PASS " : "FAIL ") << name << "\n";
    if (!ok) ++failures;
}

int main() {
    Graph g;
    g.addRoad(1, 2, 4);
    g.addRoad(1, 3, 1);
    g.addRoad(3, 2, 2);
    g.addRoad(2, 4, 5);
    g.addRoad(5, 6, 1);  // not connected to the rest

    const Route r = shortestRoute(g, 1, 4);
    check(r.found && std::abs(r.km - 8) < 1e-9, "shortest distance");
    check(r.path == std::vector<int>({1, 3, 2, 4}), "shortest path");
    check(shortestRoute(g, 2, 2).path == std::vector<int>({2}), "same start and end");
    check(!shortestRoute(g, 1, 6).found, "unreachable location");
    check(!shortestRoute(g, 1, 99).found, "unknown location");
    return failures == 0 ? 0 : 1;
}
