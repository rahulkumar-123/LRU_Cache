#pragma once

#include <unordered_map>
#include <list>
#include <mutex>
#include <stdexcept>

// Thread-safe LRU Cache implementation 
template <typename K, typename V>
class LRUCache {
    using Item = std::pair<K, V>;
    std::list<Item> items; // front is newest, back is oldest
    
    // map key to list it for fast access
    using ListIt = typename std::list<Item>::iterator;
    std::unordered_map<K, ListIt> lookup;
    
    int max_size;
    int hits = 0;
    int misses = 0;
    int evictions = 0;
    mutable std::mutex mtx; // Protects against concurrent access

    // helper to mark item as recently used
    void bump_to_front(ListIt it) {
        // just move the existing node to the front of list
        items.splice(items.begin(), items, it);
    }

public:
    LRUCache(int cap) : max_size(cap) {
        if (cap <= 0) {
            throw std::invalid_argument("capacity needs to be > 0");
        }
    }

    V get(const K& key) {
        std::lock_guard<std::mutex> lock(mtx);
        
        auto found = lookup.find(key);
        if (found == lookup.end()) {
            misses++;
            throw std::out_of_range("key missing");
        }

        hits++;
        // move to front since it was just accessed
        auto list_it = found->second;
        bump_to_front(list_it);
        
        return list_it->second;
    }

    V get_or_default(const K& key, const V& def_val) {
        std::lock_guard<std::mutex> lock(mtx);
        
        auto it = lookup.find(key);
        if (it == lookup.end()) {
            misses++;
            return def_val;
        }

        hits++;
        bump_to_front(it->second);
        return it->second->second;
    }

    void put(const K& key, const V& val) {
        std::lock_guard<std::mutex> lock(mtx);
        
        auto it = lookup.find(key);
        if (it != lookup.end()) {
            // key exists, update val and bump
            auto list_it = it->second;
            list_it->second = val;
            bump_to_front(list_it);
            return;
        }

        // new item. need to check capacity first
        bool is_full = (lookup.size() >= max_size);
        if (is_full) {
            // drop the oldest item (at the back)
            auto oldest = items.back();
            lookup.erase(oldest.first);
            items.pop_back();
            evictions++;
        }

        // insert new key-val at front
        items.push_front({key, val});
        lookup[key] = items.begin();
    }

    bool contains(const K& key) const {
        std::lock_guard<std::mutex> lock(mtx);
        return lookup.find(key) != lookup.end();
    }

    int size() const {
        std::lock_guard<std::mutex> lock(mtx);
        return (int)lookup.size();
    }

    int get_capacity() const { 
        return max_size; 
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mtx);
        lookup.clear();
        items.clear();
    }

    bool erase(const K& key) {
        std::lock_guard<std::mutex> lock(mtx);
        
        auto it = lookup.find(key);
        if (it == lookup.end()) {
            return false;
        }
        
        items.erase(it->second);
        lookup.erase(it);
        return true;
    }

    // Metrics for performance profiling
    struct Stats {
        int size;
        int capacity;
        int hits;
        int misses;
        int evictions;
    };

    Stats get_stats() const {
        std::lock_guard<std::mutex> lock(mtx);
        return { (int)lookup.size(), max_size, hits, misses, evictions };
    }
};
