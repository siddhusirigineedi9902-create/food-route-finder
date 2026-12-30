#pragma once
#include <mysql.h>

#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "Graph.h"

struct Restaurant {
    int id;
    std::string name;
    int locationId;
};

// The only class that talks to MySQL.
class Database {
public:
    Database();  // reads DB_* environment variables and connects
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    Graph loadGraph();
    std::map<int, std::string> locations();
    std::vector<Restaurant> restaurants();
    int saveOrder(int restaurantId, int customerLocationId, double km);

private:
    using Rows = std::vector<std::vector<std::string>>;

    void connect();
    void ensureConnected();
    void execute(const std::string& sql);
    Rows query(const std::string& sql);

    MYSQL* conn_ = nullptr;
    std::mutex mutex_;  // the server is multi-threaded, the connection is not
};
