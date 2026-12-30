#pragma once
#include <map>
#include <string>

#include "Database.h"
#include "Graph.h"
#include "httplib.h"

void registerRoutes(httplib::Server& server, Database& db, const Graph& graph,
                    const std::map<int, std::string>& names);
