#include <iostream>
#include <cassert>
#include <string>
#include <thread>
#include <vector>
#include <chrono>
#include "lru_cache.hpp"

class TestSuite {
private:
    int tests_passed = 0;
    int tests_failed = 0;

    void log_test(const std::string& test_name, bool passed) {
        if (passed) {
            std::cout << "[PASS] " << test_name << std::endl;
            tests_passed++;
        } else {
            std::cout << "[FAIL] " << test_name << std::endl;
            tests_failed++;
        }
    }

public:
    void run_all_tests() {
        std::cout << "\n=== LRU Cache Test Suite ===" << std::endl;
        
        test_basic_put_get();
        test_lru_eviction();
        test_cache_thrashing();
        test_duplicate_key_update();
        test_cache_overflow();
        test_get_or_default();
        test_contains_and_erase();
        test_thread_safety();
        test_concurrent_operations();
        test_edge_cases();
        
        print_summary();
    }

private:
    void test_basic_put_get() {
        LRUCache<int, std::string> cache(3);
        cache.put(1, "one");
        cache.put(2, "two");
        
        try {
            auto val = cache.get(1);
            log_test("Basic Put/Get", val == "one");
        } catch (...) {
            log_test("Basic Put/Get", false);
        }
    }

    void test_lru_eviction() {
        LRUCache<int, int> cache(3);
        cache.put(1, 10);
        cache.put(2, 20);
        cache.put(3, 30);
        
        // Access key 1 to make it recently used
        cache.get(1);
        
        // Insert new key, should evict 2 (least recently used)
        cache.put(4, 40);
        
        bool evicted = !cache.contains(2);
        bool size_ok = cache.size() == 3;
        
        log_test("LRU Eviction", evicted && size_ok);
    }

    void test_cache_thrashing() {
        // Simulate cache thrashing: repeatedly adding and removing items
        LRUCache<int, int> cache(5);
        
        bool thrashing_ok = true;
        try {
            // Add items and thrash the cache
            for (int round = 0; round < 100; round++) {
                for (int i = 0; i < 10; i++) {
                    cache.put(i, i * 100);
                }
                
                // Verify cache size never exceeds capacity
                if (cache.size() > cache.get_capacity()) {
                    thrashing_ok = false;
                    break;
                }
            }
            
            // Final verification: cache should still work correctly
            cache.clear();
            cache.put(99, 9900);
            thrashing_ok = thrashing_ok && (cache.get(99) == 9900);
            
        } catch (...) {
            thrashing_ok = false;
        }
        
        log_test("Cache Thrashing", thrashing_ok);
    }

    void test_duplicate_key_update() {
        LRUCache<std::string, int> cache(3);
        cache.put("key", 100);
        cache.put("key", 200);  // Update existing key
        
        try {
            auto val = cache.get("key");
            log_test("Duplicate Key Update", val == 200 && cache.size() == 1);
        } catch (...) {
            log_test("Duplicate Key Update", false);
        }
    }

    void test_cache_overflow() {
        LRUCache<int, std::string> cache(2);
        cache.put(1, "first");
        cache.put(2, "second");
        cache.put(3, "third");  // This should evict key 1
        
        bool overflow_handled = !cache.contains(1) && 
                               cache.contains(2) && 
                               cache.contains(3) &&
                               cache.size() == 2;
        
        log_test("Cache Overflow Handling", overflow_handled);
    }

    void test_get_or_default() {
        LRUCache<int, int> cache(3);
        cache.put(1, 100);
        
        int existing = cache.get_or_default(1, -1);
        int non_existing = cache.get_or_default(999, -1);
        
        log_test("Get or Default", existing == 100 && non_existing == -1);
    }

    void test_contains_and_erase() {
        LRUCache<std::string, std::string> cache(3);
        cache.put("key1", "value1");
        cache.put("key2", "value2");
        
        bool before_erase = cache.contains("key1");
        cache.erase("key1");
        bool after_erase = !cache.contains("key1") && cache.contains("key2");
        
        log_test("Contains and Erase", before_erase && after_erase);
    }

    void test_thread_safety() {
        // Test that concurrent operations don't corrupt state
        LRUCache<int, int> cache(100);
        
        auto writer = [&cache]() {
            for (int i = 0; i < 50; i++) {
                cache.put(i, i * 10);
            }
        };
        
        auto reader = [&cache]() {
            for (int i = 0; i < 50; i++) {
                try {
                    cache.get_or_default(i, -1);
                } catch (...) {
                    // Expected for some keys
                }
            }
        };
        
        std::thread t1(writer);
        std::thread t2(reader);
        std::thread t3(reader);
        
        t1.join();
        t2.join();
        t3.join();
        
        bool thread_safe = cache.size() > 0 && cache.size() <= cache.get_capacity();
        log_test("Thread Safety (Basic)", thread_safe);
    }

    void test_concurrent_operations() {
        // More intensive concurrent test
        LRUCache<int, int> cache(50);
        std::vector<std::thread> threads;
        
        // Create multiple writer threads
        for (int t = 0; t < 5; t++) {
            threads.emplace_back([&cache, t]() {
                for (int i = 0; i < 100; i++) {
                    cache.put(t * 100 + i, (t * 100 + i) * 10);
                }
            });
        }
        
        // Create multiple reader threads
        for (int t = 0; t < 5; t++) {
            threads.emplace_back([&cache]() {
                for (int i = 0; i < 100; i++) {
                    cache.get_or_default(i, -1);
                }
            });
        }
        
        for (auto& thread : threads) {
            thread.join();
        }
        
        // Final check
        auto stats = cache.stats();
        bool concurrent_ok = stats.first <= cache.get_capacity() && stats.first >= 0;
        
        log_test("Concurrent Operations", concurrent_ok);
    }

    void test_edge_cases() {
        bool all_passed = true;
        
        // Test with capacity 1
        LRUCache<int, int> small_cache(1);
        small_cache.put(1, 100);
        small_cache.put(2, 200);  // Should evict 1
        all_passed = all_passed && !small_cache.contains(1) && small_cache.get(2) == 200;
        
        // Test with large capacity
        LRUCache<int, int> large_cache(10000);
        for (int i = 0; i < 1000; i++) {
            large_cache.put(i, i);
        }
        all_passed = all_passed && large_cache.size() == 1000;
        
        // Test clear
        large_cache.clear();
        all_passed = all_passed && large_cache.size() == 0;
        
        // Test get_or_default on empty cache
        LRUCache<int, int> empty_cache(5);
        all_passed = all_passed && empty_cache.get_or_default(1, 999) == 999;
        
        log_test("Edge Cases", all_passed);
    }

    void print_summary() {
        std::cout << "\n=== Test Summary ===" << std::endl;
        std::cout << "Passed: " << tests_passed << std::endl;
        std::cout << "Failed: " << tests_failed << std::endl;
        std::cout << "Total:  " << tests_passed + tests_failed << std::endl;
        
        if (tests_failed == 0) {
            std::cout << "\n✓ All tests passed!" << std::endl;
        } else {
            std::cout << "\n✗ Some tests failed!" << std::endl;
        }
    }
};

int main() {
    TestSuite suite;
    suite.run_all_tests();
    return 0;
}
