#pragma once

#include <list>
#include <optional>
#include <string>
#include <unordered_map>
#include <mutex>

using namespace std;

class LruCache
{
private:

    size_t capacity_;

    list<pair<string,string>> cacheList_;

    unordered_map<
        string,
        list<pair<string,string>>::iterator
    > cacheMap_;

    mutable mutex mutex_;

public:
    explicit LruCache(size_t capacity);

    optional<string> get(const string& key);

    void put(
        const string& key,
        const string& value);

    bool remove(const string& key);

    bool exists(const string& key) const;

    size_t size() const;

    bool empty() const;

    void clear();

    void print() const;
};