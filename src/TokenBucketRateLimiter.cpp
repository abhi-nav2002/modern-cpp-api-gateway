#include "../include/TokenBucketRateLimiter.h"
#include <mutex>
using namespace std;
using namespace std::chrono;

TokenBucketRateLimiter::TokenBucketRateLimiter(
    double capacity,
    double refillRatePerSecond)
    : capacity_(capacity),
      refillRatePerSecond_(refillRatePerSecond)
{
}

void TokenBucketRateLimiter::refill(Bucket& bucket)
{
    auto now = steady_clock::now();

    duration<double> elapsed = now - bucket.lastRefillTime;

    double tokensToAdd =
        elapsed.count() * refillRatePerSecond_;

    bucket.tokens =
        min(
            capacity_,
            bucket.tokens + tokensToAdd);

    bucket.lastRefillTime = now;
}

bool TokenBucketRateLimiter::allow(const string& clientId)
{
    lock_guard<mutex> lock(mutex_);
    auto it = buckets_.find(clientId);
    if (it == buckets_.end())
    {
        buckets_[clientId] = {capacity_, steady_clock::now()};
        it = buckets_.find(clientId);
    }
    refill(it->second);

    if (it->second.tokens < 1.0)
    {
        return false;
    }

    it->second.tokens -= 1.0;

    return true;
}