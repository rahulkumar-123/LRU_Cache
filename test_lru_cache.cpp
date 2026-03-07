#include <iostream>
#include <vector>
#include <thread>
#include <string>
#include <stdexcept>
#include "lru_cache.hpp"

// quick macro to bail on failure
#define ASSERT_TRUE(cond) \
    if (!(cond)) { \
        std::cerr << "FAIL: " << #cond << " at line " << __LINE__ << "\n"; \
        exit(1); \
    }

void run_tests() {
    std::cout << "running lru cache tests...\n";

    // basic put and get
    {
        LRUCache<int, std::string> cache(2);
        cache.put(1, "a");
        cache.put(2, "b");
        ASSERT_TRUE(cache.get(1) == "a");
        
        // evict the oldest
        cache.put(3, "c");
        ASSERT_TRUE(!cache.contains(2));
        ASSERT_TRUE(cache.size() == 2);
    }

    // get_or_default
    {
        LRUCache<int, int> cache(3);
        cache.put(1, 100);
        ASSERT_TRUE(cache.get_or_default(1, -1) == 100);
        ASSERT_TRUE(cache.get_or_default(2, -1) == -1);
    }

    // stress test capacity
    {
        LRUCache<int, int> cache(5);
        for (int i = 0; i < 20; i++) {
            cache.put(i, i * 10);
        }
        ASSERT_TRUE(cache.size() == 5);
        
        // last 5 items should be 15, 16, 17, 18, 19
        ASSERT_TRUE(cache.contains(19));
        ASSERT_TRUE(cache.contains(15));
        ASSERT_TRUE(!cache.contains(14));
    }

    // thrashing / duplicate keys
    {
        LRUCache<std::string, int> cache(3);
        cache.put("key", 100);
        cache.put("key", 200);
        ASSERT_TRUE(cache.get("key") == 200);
        ASSERT_TRUE(cache.size() == 1);
        
        cache.erase("key");
        ASSERT_TRUE(!cache.contains("key"));
    }

    // thread safety checks 
    {
        LRUCache<int, int> cache(50);
        
        auto writer = [&]() {
            for (int i = 0; i < 100; i++) {
                cache.put(i, i);
            }
        };
        auto reader = [&]() {
            for (int i = 0; i < 100; i++) {
                cache.get_or_default(i, -1);
            }
        };

        std::vector<std::thread> pool;
        for (int i = 0; i < 4; i++) pool.emplace_back(writer);
        for (int i = 0; i < 4; i++) pool.emplace_back(reader);
        for (auto& t : pool) t.join();

        auto stats = cache.get_stats();
        ASSERT_TRUE(stats.size <= 50);
        ASSERT_TRUE(stats.hits > 0 || stats.misses > 0);
    }

    // hit rate tracking
    {
        LRUCache<int, int> cache(2);
        cache.put(1, 10);
        cache.get(1); // hit
        cache.get_or_default(2, 0); // miss
        
        auto s = cache.get_stats();
        ASSERT_TRUE(s.hits == 1);
        ASSERT_TRUE(s.misses == 1);
    }

    // edge cases
    {
        LRUCache<int, int> small(1);
        small.put(1, 10);
        small.put(2, 20); // boots out 1
        ASSERT_TRUE(!small.contains(1));
        ASSERT_TRUE(small.get(2) == 20);
        
        small.clear();
        ASSERT_TRUE(small.size() == 0);
    }

    std::cout << "all tests passed ok.\n";
}

int main() {
    run_tests();
    return 0;
}
