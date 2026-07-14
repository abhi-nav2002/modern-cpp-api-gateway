#pragma once

#include <cassert>
#include <iostream>

#include "../include/LruCache.h"

using namespace std;

void runLruCacheTests()
{
    cout << "\nRunning LRU Cache Tests...\n";

    LruCache cache(2);

    cache.put("A", "1");
    cache.put("B", "2");

    assert(cache.size() == 2);

    assert(cache.get("A").value() == "1");

    cache.put("C", "3");

    assert(!cache.get("B").has_value());

    cache.remove("A");

    assert(cache.size() == 1);

    cout << "LRU Cache Tests Passed\n";
}