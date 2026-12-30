cmake_minimum_required(VERSION 3.16)
project(food_route_finder CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
# Works with either the MySQL or the MariaDB client library.
pkg_search_module(MYSQL REQUIRED IMPORTED_TARGET mysqlclient libmariadb)

add_library(core src/Graph.cpp src/Dijkstra.cpp)
target_include_directories(core PUBLIC include)

add_executable(server src/main.cpp src/Database.cpp src/Routes.cpp)
target_include_directories(server SYSTEM PRIVATE third_party)
target_link_libraries(server PRIVATE core PkgConfig::MYSQL Threads::Threads)

add_executable(test_dijkstra tests/test_dijkstra.cpp)
target_link_libraries(test_dijkstra PRIVATE core)

enable_testing()
add_test(NAME dijkstra COMMAND test_dijkstra)
