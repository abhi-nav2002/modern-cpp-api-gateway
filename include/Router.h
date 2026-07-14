#pragma once

#include <string>
#include <unordered_map>

#include "Common.h"

using namespace std;

class Router
{
public:
    void addRoute(HttpMethod method,
              const string& path,
              RequestHandler handler);

    bool hasRoute(HttpMethod method,
              const string& path) const;

    HttpResponse route(const HttpRequest& request) const;
private:
    unordered_map<RouteKey,
              RequestHandler,
              RouteKeyHash> routes_;
};