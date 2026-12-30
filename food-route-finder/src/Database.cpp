#include "Database.h"

#include <cstdlib>
#include <stdexcept>

namespace {
std::string env(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return value ? value : fallback;
}
}  // namespace

Database::Database() {
    connect();
}

Database::~Database() {
    if (conn_) mysql_close(conn_);
}

void Database::connect() {
    if (conn_) mysql_close(conn_);
    conn_ = mysql_init(nullptr);
    if (!conn_) throw std::runtime_error("mysql_init failed");

    const std::string host = env("DB_HOST", "127.0.0.1");
    const std::string user = env("DB_USER", "foodapp");
    const std::string password = env("DB_PASSWORD", "");
    const std::string name = env("DB_NAME", "food_delivery");
    const unsigned port = std::stoul(env("DB_PORT", "3306"));

    if (!mysql_real_connect(conn_, host.c_str(), user.c_str(), password.c_str(),
                            name.c_str(), port, nullptr, 0)) {
        throw std::runtime_error(std::string("database connection failed: ") +
                                 mysql_error(conn_));
    }
}

void Database::ensureConnected() {
    // Idle connections get closed by the server, so reconnect if needed.
    if (mysql_ping(conn_) != 0) connect();
}

void Database::execute(const std::string& sql) {
    if (mysql_query(conn_, sql.c_str()) != 0) {
        throw std::runtime_error(std::string("query failed: ") + mysql_error(conn_));
    }
}

Database::Rows Database::query(const std::string& sql) {
    ensureConnected();
    execute(sql);

    MYSQL_RES* result = mysql_store_result(conn_);
    if (!result) throw std::runtime_error(mysql_error(conn_));

    Rows rows;
    const unsigned columns = mysql_num_fields(result);
    while (MYSQL_ROW row = mysql_fetch_row(result)) {
        std::vector<std::string> values;
        for (unsigned i = 0; i < columns; ++i) values.push_back(row[i] ? row[i] : "");
        rows.push_back(values);
    }
    mysql_free_result(result);
    return rows;
}

Graph Database::loadGraph() {
    std::lock_guard<std::mutex> lock(mutex_);
    Graph graph;
    for (const auto& row : query("SELECT from_id, to_id, distance_km FROM roads")) {
        graph.addRoad(std::stoi(row[0]), std::stoi(row[1]), std::stod(row[2]));
    }
    return graph;
}

std::map<int, std::string> Database::locations() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::map<int, std::string> result;
    for (const auto& row : query("SELECT id, name FROM locations")) {
        result[std::stoi(row[0])] = row[1];
    }
    return result;
}

std::vector<Restaurant> Database::restaurants() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Restaurant> result;
    for (const auto& row :
         query("SELECT id, name, location_id FROM restaurants ORDER BY id")) {
        result.push_back({std::stoi(row[0]), row[1], std::stoi(row[2])});
    }
    return result;
}

int Database::saveOrder(int restaurantId, int customerLocationId, double km) {
    std::lock_guard<std::mutex> lock(mutex_);
    ensureConnected();
    // Only numbers go into this statement, so SQL injection is not possible.
    // If you ever add text input, use prepared statements.
    execute("INSERT INTO orders (restaurant_id, customer_location_id, distance_km) VALUES (" +
            std::to_string(restaurantId) + ", " + std::to_string(customerLocationId) +
            ", " + std::to_string(km) + ")");
    return static_cast<int>(mysql_insert_id(conn_));
}
