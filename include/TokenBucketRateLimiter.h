#pragma once

#include <chrono>
#include <unordered_map>
#include <string>
#include <mutex>

using namespace std;
class TokenBucketRateLimiter
{
private:
    double capacity_;
    double refillRatePerSecond_;
    struct Bucket
    {
        double tokens;
        std::chrono::steady_clock::time_point lastRefillTime;
    };
    unordered_map<string, Bucket> buckets_;
    void refill(Bucket& bucket);
    mutable mutex mutex_;

public:
    TokenBucketRateLimiter(
        double capacity,
        double refillRatePerSecond);

    bool allow(const string& clientId);
};