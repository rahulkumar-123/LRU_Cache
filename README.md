# C++ LRU Cache

I needed a thread-safe LRU cache that didn't suck and wasn't bloated with a billion dependencies. I built this over a weekend to handle some heavy concurrent reads/writes without trashing the memory allocator.

It's entirely header-only, uses a standard `std::list` + `std::unordered_map` combo, and is guaranteed `O(1)` for basically everything. I also threw in a hit/miss tracker because tuning cache sizes blind is a nightmare.

## Why this one?
- **It's actually O(1):** No background cleaner threads, no amortized garbage collection loops. When you `put()` or `get()`, it does the hash lookup and splices the linked list node in one shot.
- **Thread-safe out of the box:** Slapped a `std::mutex` on it. Readers/writers are locked per-operation. If you need a lock-free cache, use something else. If you just need your cache not to segfault when 4 threads hit it at once, use this.
- **Zero dependencies:** Standard library only (`<list>`, `<unordered_map>`, `<mutex>`).
- **Includes metrics:** Call `.get_stats()` to see exactly how many hits and misses you're getting so you know if your cache size is actually working.

## Quick Start

Just drop `lru_cache.hpp` into your project. That's it. 

```cpp
#include "lru_cache.hpp"

// Setup for 1000 items
LRUCache<std::string, int> cache(1000);

// Thread-safe reads and writes
cache.put("session_123", 42);

// get_or_default is your best friend
int val = cache.get_or_default("session_123", -1);

// Tuning your capacity
auto stats = cache.get_stats();
std::cout << "Hits: " << stats.hits << " Misses: " << stats.misses << "\n";
```

## Performance 

I benchmarked this on my machine and the throughput scales exactly flat, no matter how big the cache size gets. 

At a high level:
- Fits into ~150 lines of code. No massive class hierarchies. 
- You can thrash it with duplicate keys/heavy concurrent loads and it stays locked to its memory limit. 
- Tested the hell out of the eviction edge cases (capacity=1, heavy concurrency, duplicate keys). Check `test_lru_cache.cpp` if you want proof.

## Running the Tests
I wrote a quick standalone test suite without a heavy framework like GTest so anyone can just compile and run it instantly.

```bash
g++ test_lru_cache.cpp -o tests -std=c++11 -pthread
./tests
```

## License
Do whatever you want with it. 
