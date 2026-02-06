#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include "lru_cache.hpp"

void example_basic_usage() {
    std::cout << "\n=== Basic Usage Example ===" << std::endl;
    
    // Create a cache with capacity 3
    LRUCache<std::string, int> cache(3);
    
    // Insert key-value pairs
    cache.put("apple", 5);
    cache.put("banana", 3);
    cache.put("orange", 7);
    
    std::cout << "Cache size: " << cache.size() << std::endl;
    
    // Retrieve values
    std::cout << "apple count: " << cache.get("apple") << std::endl;
    std::cout << "banana count: " << cache.get("banana") << std::endl;
    
    // Insert a new item (should evict "orange" as it's LRU)
    cache.put("grape", 4);
    std::cout << "After adding grape, cache size: " << cache.size() << std::endl;
    
    // Check if items exist
    std::cout << "grape exists: " << (cache.contains("grape") ? "yes" : "no") << std::endl;
    std::cout << "orange exists: " << (cache.contains("orange") ? "yes" : "no") << std::endl;
}

void example_lru_policy() {
    std::cout << "\n=== LRU Eviction Policy Example ===" << std::endl;
    
    LRUCache<int, std::string> cache(3);
    
    cache.put(1, "first");
    cache.put(2, "second");
    cache.put(3, "third");
    
    std::cout << "Initial cache (capacity=3):" << std::endl;
    std::cout << "  1->first, 2->second, 3->third" << std::endl;
    
    // Access item 1, making it most recently used
    cache.get(1);
    std::cout << "\nAfter accessing key 1 (most recently used)" << std::endl;
    
    // Add new item, evicts key 2 (least recently used)
    cache.put(4, "fourth");
    std::cout << "Added key 4, evicted key 2 (LRU)" << std::endl;
    std::cout << "Cache now contains: 1, 3, 4" << std::endl;
    std::cout << "Verification - key 2 exists: " << (cache.contains(2) ? "yes" : "no") << std::endl;
}

void example_thread_safety() {
    std::cout << "\n=== Thread-Safe Operations Example ===" << std::endl;
    
    LRUCache<int, int> cache(100);
    
    // Writer thread
    std::thread writer([&cache]() {
        for (int i = 0; i < 50; i++) {
            cache.put(i, i * 100);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        std::cout << "Writer thread completed" << std::endl;
    });
    
    // Reader thread
    std::thread reader([&cache]() {
        for (int i = 0; i < 50; i++) {
            try {
                int value = cache.get_or_default(i, -1);
                if (value != -1) {
                    // Successfully retrieved
                }
            } catch (...) {
                // Item not yet in cache
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        std::cout << "Reader thread completed" << std::endl;
    });
    
    writer.join();
    reader.join();
    
    auto stats = cache.stats();
    std::cout << "Final cache state: " << stats.first << "/" << stats.second 
              << " items" << std::endl;
}

void example_get_or_default() {
    std::cout << "\n=== Get or Default Example ===" << std::endl;
    
    LRUCache<std::string, std::string> cache(5);
    
    cache.put("user:1", "Alice");
    cache.put("user:2", "Bob");
    
    std::string user1 = cache.get_or_default("user:1", "Unknown");
    std::string user3 = cache.get_or_default("user:3", "Unknown");
    
    std::cout << "user:1 = " << user1 << std::endl;
    std::cout << "user:3 = " << user3 << " (default value)" << std::endl;
}

void example_cache_with_custom_types() {
    std::cout << "\n=== Cache with Custom Data Types Example ===" << std::endl;
    
    struct UserProfile {
        std::string name;
        int age;
        
        UserProfile(const std::string& n, int a) : name(n), age(a) {}
    };
    
    LRUCache<int, UserProfile> user_cache(5);
    
    user_cache.put(1, UserProfile("Alice", 25));
    user_cache.put(2, UserProfile("Bob", 30));
    
    UserProfile alice = user_cache.get(1);
    std::cout << "User 1: " << alice.name << ", Age: " << alice.age << std::endl;
    
    UserProfile bob = user_cache.get(2);
    std::cout << "User 2: " << bob.name << ", Age: " << bob.age << std::endl;
}

void example_performance() {
    std::cout << "\n=== Performance Demonstration (O(1) Operations) ===" << std::endl;
    
    LRUCache<int, int> cache(10000);
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Insert 10000 items
    for (int i = 0; i < 10000; i++) {
        cache.put(i, i * 2);
    }
    
    // Random access
    for (int i = 0; i < 1000; i++) {
        cache.get(i * 10 % 10000);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "Inserted 10000 items and performed 1000 random accesses" << std::endl;
    std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
    std::cout << "Average time per operation: " << 
              (static_cast<double>(duration.count()) / 11000.0) << " ms" << std::endl;
}

int main() {
    std::cout << "╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║   High-Performance LRU Cache Engine - Examples         ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
    
    example_basic_usage();
    example_lru_policy();
    example_get_or_default();
    example_cache_with_custom_types();
    example_thread_safety();
    example_performance();
    
    std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║   All examples completed successfully!                 ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
    
    return 0;
}
