#pragma once

#include <atomic>

class MetricsCollector
{
private:

    std::atomic<size_t> totalRequests_;
    std::atomic<size_t> allowedRequests_;
    std::atomic<size_t> rateLimitedRequests_;
    std::atomic<size_t> cacheHits_;
    std::atomic<size_t> cacheMisses_;

public:

    MetricsCollector();

    void recordRequest();

    void recordAllowedRequest();

    void recordRateLimitedRequest();

    void recordCacheHit();

    void recordCacheMiss();

    size_t getTotalRequests() const;

    size_t getAllowedRequests() const;

    size_t getRateLimitedRequests() const;

    size_t getCacheHits() const;

    size_t getCacheMisses() const;

    void printReport() const;
};