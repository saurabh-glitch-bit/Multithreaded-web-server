#ifndef CACHE_H
#define CACHE_H

#include <unordered_map>
#include <list>
#include <string>
#include <mutex>

class LRUCache {
private:
    size_t capacity;
    std::list<std::pair<std::string, std::string>> cache_list;
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> cache_map;
    std::mutex cache_mutex;

public:
    LRUCache(size_t cap) : capacity(cap) {}

    bool get(const std::string& key, std::string& value) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        auto it = cache_map.find(key);
        if (it == cache_map.end()) return false;

        // Move accessed item to the front (most recently used)
        cache_list.splice(cache_list.begin(), cache_list, it->second);
        value = it->second->second;
        return true;
    }

    void put(const std::string& key, const std::string& value) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        auto it = cache_map.find(key);
        if (it != cache_map.end()) {
            it->second->second = value;
            cache_list.splice(cache_list.begin(), cache_list, it->second);
            return;
        }
        if (cache_list.size() >= capacity) {
            auto last = cache_list.back();
            cache_map.erase(last.first);
            cache_list.pop_back();
        }
        cache_list.emplace_front(key, value);
        cache_map[key] = cache_list.begin();
    }
};

#endif