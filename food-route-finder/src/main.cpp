#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

#include "Database.h"
#include "Routes.h"

int main() {
    try {
        Database db;
        const Graph graph = db.loadGraph();  // loaded once; restart after editing roads
        const auto names = db.locations();

        httplib::Server server;
        registerRoutes(server, db, graph, names);
        server.set_exception_handler(
            [](const httplib::Request&, httplib::Response& res, std::exception_ptr ep) {
                try {
                    std::rethrow_exception(ep);
                } catch (const std::exception& e) {
                    std::cerr << e.what() << "\n";  // details stay in the server log
                }
                res.status = 500;
                res.set_content("{\"error\":\"server error\"}", "application/json");
            });
        server.set_logger([](const httplib::Request& req, const httplib::Response& res) {
            std::cout << req.method << " " << req.path << " " << res.status << std::endl;
        });

        const char* hostEnv = std::getenv("HOST");
        const char* portEnv = std::getenv("PORT");
        const std::string host = hostEnv ? hostEnv : "127.0.0.1";
        const int port = portEnv ? std::stoi(portEnv) : 8080;

        std::cout << "Listening on " << host << ":" << port << std::endl;
        if (!server.listen(host, port)) {
            std::cerr << "could not start server on port " << port << "\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return 0;
}
