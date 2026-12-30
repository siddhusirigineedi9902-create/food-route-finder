#include "Graph.h"

#include <stdexcept>

void Graph::addRoad(int from, int to, double km) {
    // Dijkstra gives wrong answers with negative distances.
    if (km < 0) throw std::invalid_argument("road length cannot be negative");
    adj_[from].push_back({to, km});
    adj_[to].push_back({from, km});
}

bool Graph::hasLocation(int id) const {
    return adj_.count(id) > 0;
}

const std::vector<Edge>& Graph::neighbours(int id) const {
    static const std::vector<Edge> none;
    auto it = adj_.find(id);
    return it == adj_.end() ? none : it->second;
}
