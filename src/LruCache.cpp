#include "../include/LruCache.h"
#include <iostream>
#include <mutex>
LruCache::LruCache(size_t capacity)
    : capacity_(capacity)
{
}

optional<string>
LruCache::get(const string& key)
{
    lock_guard<mutex> lock(mutex_);
    auto it = cacheMap_.find(key);

    if (it == cacheMap_.end())
    {
        return nullopt;
    }

    cacheList_.splice(
        cacheList_.begin(),
        cacheList_,
        it->second);

    return it->second->second;
}

void LruCache::put(
    const string& key,
    const string& value)
{
    lock_guard<mutex> lock(mutex_);
    auto it = cacheMap_.find(key);

    if (it != cacheMap_.end())
    {
        it->second->second = value;

        cacheList_.splice(
            cacheList_.begin(),
            cacheList_,
            it->second);

        return;
    }

    if (cacheMap_.size() >= capacity_)
    {
        auto lru = cacheList_.back();

        cacheMap_.erase(lru.first);

        cacheList_.pop_back();
    }

    cacheList_.push_front({key, value});

    cacheMap_[key] = cacheList_.begin();
}

bool LruCache::remove(const string& key)
{
    lock_guard<mutex> lock(mutex_);
    auto it = cacheMap_.find(key);

    if (it == cacheMap_.end())
    {
        return false;
    }

    cacheList_.erase(it->second);

    cacheMap_.erase(it);

    return true;
}

bool LruCache::exists(const string& key) const
{
    lock_guard<mutex> lock(mutex_);
    return cacheMap_.contains(key);
}

size_t LruCache::size() const
{
    lock_guard<mutex> lock(mutex_);
    return cacheMap_.size();
}

bool LruCache::empty() const
{
    lock_guard<mutex> lock(mutex_);
    return cacheMap_.empty();
}

void LruCache::clear()
{
    lock_guard<mutex> lock(mutex_);
    cacheMap_.clear();
    cacheList_.clear();
}

void LruCache::print() const
{
    lock_guard<mutex> lock(mutex_);
    cout << "\nCache State\n";

    for (const auto& [key, value] : cacheList_)
    {
        cout << key
             << " : "
             << value
             << "\n";
    }

    cout << endl;
}