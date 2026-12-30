#include "Dijkstra.h"

#include <algorithm>
#include <functional>
#include <queue>
#include <unordered_map>
#include <utility>

Route shortestRoute(const Graph& graph, int src, int dest) {
    Route route;
    if (!graph.hasLocation(src) || !graph.hasLocation(dest)) return route;

    using State = std::pair<double, int>;  // (distance so far, location)
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    std::unordered_map<int, double> best{{src, 0.0}};
    std::unordered_map<int, int> parent;
    pq.push({0.0, src});

    while (!pq.empty()) {
        auto [dist, node] = pq.top();
        pq.pop();
        if (dist > best[node]) continue;  // outdated entry

        if (node == dest) {
            route.found = true;
            route.km = dist;
            for (int at = dest; at != src; at = parent[at]) route.path.push_back(at);
            route.path.push_back(src);
            std::reverse(route.path.begin(), route.path.end());
            return route;
        }

        for (const Edge& e : graph.neighbours(node)) {
            double next = dist + e.km;
            auto it = best.find(e.to);
            if (it == best.end() || next < it->second) {
                best[e.to] = next;
                parent[e.to] = node;
                pq.push({next, e.to});
            }
        }
    }
    return route;  // no road connects them
}
