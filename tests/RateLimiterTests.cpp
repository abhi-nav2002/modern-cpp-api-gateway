#pragma once

#include <cassert>
#include <iostream>

#include "../include/TokenBucketRateLimiter.h"

using namespace std;

void runRateLimiterTests()
{
    cout << "\nRunning Rate Limiter Tests...\n";

    TokenBucketRateLimiter limiter(
        2,
        1);

    assert(limiter.allow("Client"));

    assert(limiter.allow("Client"));

    assert(!limiter.allow("Client"));

    cout << "Rate Limiter Tests Passed\n";
}