#include "../include/MetricsCollector.h"

#include <iostream>

using namespace std;

MetricsCollector::MetricsCollector()
    : totalRequests_(0),
      allowedRequests_(0),
      rateLimitedRequests_(0),
      cacheHits_(0),
      cacheMisses_(0)
{
}

void MetricsCollector::recordRequest()
{
    ++totalRequests_;
}

void MetricsCollector::recordAllowedRequest()
{
    ++allowedRequests_;
}

void MetricsCollector::recordRateLimitedRequest()
{
    ++rateLimitedRequests_;
}

void MetricsCollector::recordCacheHit()
{
    ++cacheHits_;
}

void MetricsCollector::recordCacheMiss()
{
    ++cacheMisses_;
}

size_t MetricsCollector::getTotalRequests() const
{
    return totalRequests_;
}

size_t MetricsCollector::getAllowedRequests() const
{
    return allowedRequests_;
}

size_t MetricsCollector::getRateLimitedRequests() const
{
    return rateLimitedRequests_;
}

size_t MetricsCollector::getCacheHits() const
{
    return cacheHits_;
}

size_t MetricsCollector::getCacheMisses() const
{
    return cacheMisses_;
}

void MetricsCollector::printReport() const
{
    cout << "\n===== Metrics Report =====\n";

    cout << "Total Requests      : "
         << totalRequests_ << endl;

    cout << "Allowed Requests    : "
         << allowedRequests_ << endl;

    cout << "Rate Limited        : "
         << rateLimitedRequests_ << endl;

    cout << "Cache Hits          : "
         << cacheHits_ << endl;

    cout << "Cache Misses        : "
         << cacheMisses_ << endl;

    cout << "==========================\n";
}