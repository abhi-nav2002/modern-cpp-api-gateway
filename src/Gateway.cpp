#include "../include/Gateway.h"
#include "../include/Logger.h"

using namespace std;

Gateway::Gateway(size_t cacheCapacity,
                 double capacity,
                 double refillRatePerSecond)
    : cache_(cacheCapacity),
      rateLimiter_(capacity, refillRatePerSecond)
{
}

void Gateway::addRoute(HttpMethod method,
                       const string& path,
                       RequestHandler handler)
{
    router_.addRoute(method, path, move(handler));
}

HttpResponse Gateway::processRequest(const string& clientId,
                                     const HttpRequest& request)
{
    metrics_.recordRequest();

    if (!rateLimiter_.allow(clientId))
    {
        metrics_.recordRateLimitedRequest();

        HttpResponse response;
        response.setStatus(429);
        response.setBody("Too Many Requests");
        Logger::warning(
        clientId +
        " was rate limited.");
        return response;
    }

    metrics_.recordAllowedRequest();

    // Cache Key
    string cacheKey =
        to_string(static_cast<int>(request.getMethod()))
        + ":" +
        request.getPath();

    // Try cache
    auto cachedResponse = cache_.get(cacheKey);

    if (cachedResponse.has_value())
    {
        metrics_.recordCacheHit();
        Logger::info(
        "Cache Hit : " +
        request.getPath());
        HttpResponse response;
        response.setStatus(200);
        response.setBody(cachedResponse.value());

        return response;
    }

    metrics_.recordCacheMiss();
    Logger::info(
    "Cache Miss : " +
    request.getPath());

    // Route request
    HttpResponse response = router_.route(request);

    // Cache successful responses
    if (response.getStatus() == 200)
    {
        cache_.put(
            cacheKey,
            response.getBody());
    }
    Logger::info(
    request.getPath()
    + " -> "
    + to_string(response.getStatus()));
    return response;
}
void Gateway::printMetrics() const
{
    metrics_.printReport();
}