#include "Routes.h"

#include <cmath>
#include <cstdio>
#include <sstream>

#include "Dijkstra.h"

namespace {
const double kSpeedKmPerHour = 25.0;
const int kPrepMinutes = 15;

std::string jsonText(const std::string& text) {
    std::string out = "\"";
    for (unsigned char c : text) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if (c < 0x20) {
            char buffer[8];
            std::snprintf(buffer, sizeof buffer, "\\u%04x", c);
            out += buffer;
        } else {
            out += c;
        }
    }
    return out + "\"";
}

void sendJson(httplib::Response& res, const std::string& body, int status = 200) {
    res.status = status;
    res.set_content(body, "application/json");
}

void sendError(httplib::Response& res, int status, const std::string& message) {
    sendJson(res, "{\"error\":" + jsonText(message) + "}", status);
}

// Accepts only a whole positive number such as "12".
bool readId(const httplib::Request& req, const std::string& key, int& out) {
    const std::string value = req.get_param_value(key);
    if (value.empty() || value.size() > 9 ||
        value.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    out = std::stoi(value);
    return out > 0;
}

std::string routeFields(const Route& route, const std::map<int, std::string>& names) {
    std::ostringstream out;
    out << "\"distance_km\":" << route.km << ",\"estimated_minutes\":"
        << kPrepMinutes + static_cast<int>(std::ceil(route.km / kSpeedKmPerHour * 60))
        << ",\"path\":[";
    for (size_t i = 0; i < route.path.size(); ++i) {
        auto it = names.find(route.path[i]);
        out << (i ? "," : "") << jsonText(it == names.end() ? "unknown" : it->second);
    }
    out << "]";
    return out.str();
}
}  // namespace

void registerRoutes(httplib::Server& server, Database& db, const Graph& graph,
                    const std::map<int, std::string>& names) {
    server.Get("/locations", [&names](const httplib::Request&, httplib::Response& res) {
        std::ostringstream out;
        out << "[";
        bool first = true;
        for (const auto& [id, name] : names) {
            out << (first ? "" : ",") << "{\"id\":" << id << ",\"name\":" << jsonText(name) << "}";
            first = false;
        }
        out << "]";
        sendJson(res, out.str());
    });

    server.Get("/restaurants", [&db](const httplib::Request&, httplib::Response& res) {
        std::ostringstream out;
        out << "[";
        bool first = true;
        for (const Restaurant& r : db.restaurants()) {
            out << (first ? "" : ",") << "{\"id\":" << r.id << ",\"name\":" << jsonText(r.name)
                << ",\"location_id\":" << r.locationId << "}";
            first = false;
        }
        out << "]";
        sendJson(res, out.str());
    });

    server.Get("/route", [&graph, &names](const httplib::Request& req, httplib::Response& res) {
        int from = 0, to = 0;
        if (!readId(req, "from", from) || !readId(req, "to", to)) {
            return sendError(res, 400, "use /route?from=1&to=8");
        }
        const Route route = shortestRoute(graph, from, to);
        if (!route.found) return sendError(res, 404, "no route found");
        sendJson(res, "{" + routeFields(route, names) + "}");
    });

    server.Post("/orders", [&db, &graph, &names](const httplib::Request& req,
                                                 httplib::Response& res) {
        int restaurantId = 0, locationId = 0;
        if (!readId(req, "restaurant_id", restaurantId) ||
            !readId(req, "location_id", locationId)) {
            return sendError(res, 400, "send restaurant_id and location_id");
        }
        for (const Restaurant& r : db.restaurants()) {
            if (r.id != restaurantId) continue;
            const Route route = shortestRoute(graph, r.locationId, locationId);
            if (!route.found) return sendError(res, 404, "no route found");
            const int orderId = db.saveOrder(restaurantId, locationId, route.km);
            return sendJson(res, "{\"order_id\":" + std::to_string(orderId) + "," +
                                     routeFields(route, names) + "}", 201);
        }
        sendError(res, 404, "restaurant not found");
    });
}
