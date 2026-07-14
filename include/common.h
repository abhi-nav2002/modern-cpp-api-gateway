#pragma once

#include <functional>

#include "HttpRequest.h"
#include "HttpResponse.h"

using namespace std;

using RequestHandler = function<HttpResponse(const HttpRequest&)>;

struct RouteKey
{
    HttpMethod method;
    string path;

    bool operator==(const RouteKey& other) const
    {
        return method == other.method &&
               path == other.path;
    }
};

struct RouteKeyHash
{
    size_t operator()(const RouteKey& key) const
    {
        size_t hash1 = hash<int>{}(static_cast<int>(key.method));
        size_t hash2 = hash<string>{}(key.path);

        return hash1 ^ (hash2 << 1);
    }
};