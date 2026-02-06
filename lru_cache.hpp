#pragma once

#include <unordered_map>
#include <list>
#include <mutex>
#include <memory>
#include <stdexcept>

/**
 * @class LRUCache
 * @brief A thread-safe, high-performance LRU Cache with O(1) get and put operations
 * 
 * This template class implements a generic Key-Value store with Least Recently Used (LRU)
 * eviction policy. It uses a combination of:
 * - unordered_map for O(1) key lookup
 * - doubly-linked list for O(1) node removal and insertion
 * - mutex for thread-safe operations
 * 
 * @tparam K Key type
 * @tparam V Value type
 */
template <typename K, typename V>
class LRUCache {
private:
    /**
     * @struct Node
     * @brief Represents a cache entry in the doubly-linked list
     */
    struct Node {
        K key;
        V value;
        
        Node(const K& k, const V& v) : key(k), value(v) {}
    };

    // Type aliases for clarity
    using ListIterator = typename std::list<Node>::iterator;
    using CacheEntry = std::pair<ListIterator, V>;
    
    int capacity;
    std::list<Node> doubly_linked_list;  // MRU at front, LRU at back
    std::unordered_map<K, ListIterator> cache_map;
    mutable std::mutex cache_mutex;

    /**
     * @brief Move a node to the front (mark as most recently used)
     * @param it Iterator to the node to move
     */
    void moveToFront(ListIterator it) {
        doubly_linked_list.splice(doubly_linked_list.begin(), doubly_linked_list, it);
    }

    /**
     * @brief Remove the least recently used item (back of the list)
     */
    void evictLRU() {
        if (!doubly_linked_list.empty()) {
            const Node& lru_node = doubly_linked_list.back();
            cache_map.erase(lru_node.key);
            doubly_linked_list.pop_back();
        }
    }

public:
    /**
     * @brief Constructor
     * @param cap Maximum capacity of the cache
     * @throws std::invalid_argument if capacity <= 0
     */
    explicit LRUCache(int cap) : capacity(cap) {
        if (cap <= 0) {
            throw std::invalid_argument("Cache capacity must be positive");
        }
    }

    /**
     * @brief Retrieves a value from the cache
     * @param key The key to look up
     * @return The associated value if key exists
     * @throws std::out_of_range if key doesn't exist
     * @complexity O(1) average case
     */
    V get(const K& key) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        
        auto it = cache_map.find(key);
        if (it == cache_map.end()) {
            throw std::out_of_range("Key not found in cache");
        }

        // Move accessed node to front (most recently used)
        moveToFront(it->second);
        return it->second->value;
    }

    /**
     * @brief Safely retrieves a value with a default fallback
     * @param key The key to look up
     * @param default_value Value to return if key doesn't exist
     * @return The associated value or default_value
     * @complexity O(1) average case
     */
    V get_or_default(const K& key, const V& default_value) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        
        auto it = cache_map.find(key);
        if (it == cache_map.end()) {
            return default_value;
        }

        moveToFront(it->second);
        return it->second->value;
    }

    /**
     * @brief Inserts or updates a key-value pair in the cache
     * @param key The key to insert/update
     * @param value The value to associate with the key
     * @complexity O(1) average case
     */
    void put(const K& key, const V& value) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        
        auto it = cache_map.find(key);
        
        if (it != cache_map.end()) {
            // Key exists, update value and move to front
            it->second->value = value;
            moveToFront(it->second);
        } else {
            // Key doesn't exist, add new entry
            if (static_cast<int>(cache_map.size()) >= capacity) {
                evictLRU();
            }

            // Insert at front (most recently used)
            doubly_linked_list.emplace_front(key, value);
            cache_map[key] = doubly_linked_list.begin();
        }
    }

    /**
     * @brief Checks if a key exists in the cache
     * @param key The key to check
     * @return True if key exists, false otherwise
     * @complexity O(1) average case
     */
    bool contains(const K& key) const {
        std::lock_guard<std::mutex> lock(cache_mutex);
        return cache_map.find(key) != cache_map.end();
    }

    /**
     * @brief Returns the current number of items in the cache
     * @return Number of cached items
     * @complexity O(1)
     */
    int size() const {
        std::lock_guard<std::mutex> lock(cache_mutex);
        return static_cast<int>(cache_map.size());
    }

    /**
     * @brief Returns the maximum capacity of the cache
     * @return Capacity
     * @complexity O(1)
     */
    int get_capacity() const {
        return capacity;
    }

    /**
     * @brief Clears all items from the cache
     * @complexity O(n) where n is the number of items
     */
    void clear() {
        std::lock_guard<std::mutex> lock(cache_mutex);
        cache_map.clear();
        doubly_linked_list.clear();
    }

    /**
     * @brief Removes a specific key from the cache
     * @param key The key to remove
     * @return True if key was removed, false if key didn't exist
     * @complexity O(1) average case
     */
    bool erase(const K& key) {
        std::lock_guard<std::mutex> lock(cache_mutex);
        
        auto it = cache_map.find(key);
        if (it == cache_map.end()) {
            return false;
        }

        doubly_linked_list.erase(it->second);
        cache_map.erase(it);
        return true;
    }

    /**
     * @brief Returns a non-modifiable reference to the cache's current statistics
     * @return A tuple of (size, capacity)
     * @complexity O(1)
     */
    std::pair<int, int> stats() const {
        std::lock_guard<std::mutex> lock(cache_mutex);
        return {static_cast<int>(cache_map.size()), capacity};
    }

    // Delete copy operations to prevent accidental sharing of cache state
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    // Allow move semantics
    LRUCache(LRUCache&&) noexcept = default;
    LRUCache& operator=(LRUCache&&) noexcept = default;

    /**
     * @brief Destructor
     */
    ~LRUCache() = default;
};
