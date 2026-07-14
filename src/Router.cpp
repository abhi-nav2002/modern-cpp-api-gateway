#include "../include/Router.h"

using namespace std;

void Router::addRoute(HttpMethod method,
                      const string& path,
                      RequestHandler handler)
{
    routes_[{method, path}] = move(handler);
}

bool Router::hasRoute(HttpMethod method,
                      const string& path) const
{
    return routes_.find({method, path}) != routes_.end();
}

HttpResponse Router::route(const HttpRequest& request) const
{
    auto it = routes_.find(
    {
        request.getMethod(),
        request.getPath()
    });

    if (it == routes_.end())
    {
        HttpResponse response;
        response.setStatus(404);
        response.setBody("Route Not Found");

        return response;
    }

    return it->second(request);
}