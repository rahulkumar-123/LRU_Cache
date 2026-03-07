#include <iostream>
#include <string>
#include "lru_cache.hpp"

int main() {
    // quick demo of how to use the cache
    LRUCache<std::string, int> cache(3);

    std::cout << "adding some fruit...\n";
    cache.put("apple", 5);
    cache.put("banana", 3);
    cache.put("orange", 7);

    std::cout << "apple count: " << cache.get("apple") << "\n";
    
    std::cout << "adding grape (should kick out banana since apple was just used)\n";
    cache.put("grape", 4);

    std::cout << "banana still here? " << (cache.contains("banana") ? "yes" : "no") << "\n";
    std::cout << "orange still here? " << (cache.contains("orange") ? "yes" : "no") << "\n";
    
    // safe gets
    std::cout << "missing fruit count: " << cache.get_or_default("kiwi", 0) << "\n";

    auto stats = cache.get_stats();
    std::cout << "cache performance: " << stats.hits << " hits, " << stats.misses << " misses\n";

    return 0;
}
