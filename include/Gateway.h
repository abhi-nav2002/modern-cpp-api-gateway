#pragma once

#include "LruCache.h"
#include "MetricsCollector.h"
#include "Router.h"
#include "TokenBucketRateLimiter.h"

using namespace std;

class Gateway
{
public:
    Gateway(size_t cacheCapacity,
        double capacity,
        double refillRatePerSecond);

    void addRoute(HttpMethod method,
                  const string& path,
                  RequestHandler handler);

    HttpResponse processRequest(const string& clientId,
                                const HttpRequest& request);

    void printMetrics() const;

private:
    Router router_;

    LruCache cache_;

    TokenBucketRateLimiter rateLimiter_;

    MetricsCollector metrics_;
};