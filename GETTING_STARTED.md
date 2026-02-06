# Getting Started with LRU Cache Engine

Welcome to the High-Performance LRU Cache implementation! This guide will help you get up and running.

---

## 📦 What You Have

A production-ready, thread-safe LRU cache with:
- **O(1) performance** on get, put, contains, erase
- **Thread-safe operations** with mutex synchronization
- **Generic templates** supporting any key-value types
- **Cache thrashing resilience** with no performance degradation
- **Comprehensive test suite** with 10+ test scenarios
- **Detailed documentation** and performance analysis

---

## 🚀 Getting Started in 5 Minutes

### Step 1: Build the Project

**Windows:**
```batch
cd d:\RAHUL\LRU
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

**Linux/macOS:**
```bash
cd ~/RAHUL/LRU  # or your path
mkdir build
cd build
cmake ..
cmake --build .
```

### Step 2: Run Tests

```bash
cmake --build . --target run_tests
```

**Expected Output:**
```
=== LRU Cache Test Suite ===
[PASS] Basic Put/Get
[PASS] LRU Eviction
[PASS] Cache Thrashing
[PASS] Thread Safety
[PASS] Concurrent Operations
...
=== Test Summary ===
Passed: 10
Failed: 0
Total:  10

✓ All tests passed!
```

### Step 3: Run Examples

```bash
cmake --build . --target run_examples
```

This demonstrates real-world usage patterns and performance benchmarks.

### Step 4: Use in Your Code

```cpp
#include "lru_cache.hpp"

int main() {
    // Create cache with capacity 100
    LRUCache<std::string, int> cache(100);
    
    // Store values
    cache.put("user:1", 42);
    cache.put("user:2", 100);
    
    // Retrieve values (O(1))
    int user1_score = cache.get("user:1");
    
    // Safe retrieval with default
    int user3_score = cache.get_or_default("user:3", 0);
    
    return 0;
}
```

---

## 📚 Documentation Structure

### For Quick Start
→ Start with **QUICK_REFERENCE.md**  
- API cheat sheet
- Common patterns  
- Performance summary
- Quick tips

### For Understanding Design
→ Read **ARCHITECTURE.md**  
- Data structure design
- Algorithm walkthrough
- Threading model
- Implementation decisions

### For Performance Analysis
→ Check **BENCHMARKS.md**  
- Real performance numbers
- Benchmarking scenarios
- Scaling analysis
- Tuning guidelines

### For Full Details
→ See **PROJECT_SUMMARY.md**  
- Complete project overview
- All features listed
- Production readiness checklist

### For Learning Implementation
→ Study the **Source Code**:
- `lru_cache.hpp` - Main implementation (~180 lines)
- `test_lru_cache.cpp` - Test examples (~350 lines)
- `example_usage.cpp` - Usage patterns (~250 lines)

---

## 🎯 Common Tasks

### Task 1: Create a Cache for Your Type

```cpp
struct User {
    std::string name;
    int age;
};

// Cache mapping user ID to User object
LRUCache<int, User> user_cache(1000);

// Add user
user_cache.put(1, User{"Alice", 25});

// Retrieve user
User alice = user_cache.get(1);
```

### Task 2: Handle Cache Misses Gracefully

```cpp
LRUCache<std::string, std::string> cache(100);

// Option 1: Exception handling
try {
    std::string value = cache.get("key");
} catch (const std::out_of_range&) {
    std::cerr << "Cache miss\n";
}

// Option 2: Default value (preferred)
std::string value = cache.get_or_default("key", "default");
```

### Task 3: Update Existing Value

```cpp
LRUCache<int, int> cache(100);

// First insertion
cache.put(1, 100);

// Update existing key (also makes it most recently used)
cache.put(1, 200);  // Value changes to 200

// Value is updated, size stays same
assert(cache.size() == 1);
```

### Task 4: Monitor Cache Health

```cpp
auto [size, capacity] = cache.stats();

double utilization = (double)size / capacity * 100;
std::cout << "Cache utilization: " << utilization << "%\n";

if (utilization > 90) {
    std::cout << "Warning: Cache nearly full\n";
}
```

### Task 5: Use in Multi-threaded Code

```cpp
LRUCache<int, int> cache(1000);

// Reader thread
std::thread reader([&cache]() {
    for (int i = 0; i < 10000; i++) {
        int val = cache.get_or_default(i, -1);
    }
});

// Writer thread
std::thread writer([&cache]() {
    for (int i = 0; i < 10000; i++) {
        cache.put(i, i * 2);
    }
});

reader.join();
writer.join();
// No data races - mutex handles synchronization
```

---

## 🔧 Integration Guide

### Include in Your Project

Option 1: Copy header file
```bash
cp lru_cache.hpp /path/to/your/project/include/
```

Then in your code:
```cpp
#include "lru_cache.hpp"
```

Option 2: Use as submodule (Git)
```bash
git submodule add <repo-url> vendor/lru-cache
```

### Compiler Requirements

- **Minimum**: C++17
- **Compiler**: GCC 7+, Clang 5+, MSVC 2017+

### Build Integration

Using CMake:
```cmake
add_subdirectory(vendor/lru-cache)
# lru-cache is header-only, no linking needed
```

Using Make:
```makefile
CXXFLAGS += -std=c++17 -I/path/to/lru-cache -pthread
```

---

## 🧪 Testing Your Integration

Create a simple test file:

```cpp
// test_integration.cpp
#include "lru_cache.hpp"
#include <iostream>

int main() {
    LRUCache<int, std::string> cache(10);
    
    // Test 1: Basic operations
    cache.put(1, "hello");
    assert(cache.get(1) == "hello");
    
    // Test 2: Default value
    assert(cache.get_or_default(999, "missing") == "missing");
    
    // Test 3: Contains
    assert(cache.contains(1));
    assert(!cache.contains(999));
    
    // Test 4: Erase
    cache.erase(1);
    assert(!cache.contains(1));
    
    std::cout << "✓ All integration tests passed!\n";
    return 0;
}
```

Compile and run:
```bash
g++ -std=c++17 -pthread test_integration.cpp -o test_integration
./test_integration
```

---

## 📊 Choosing Cache Capacity

| Use Case | Capacity | Reasoning |
|----------|----------|-----------|
| Small cache | 16-128 | Quick lookups, minimal memory |
| Medium cache | 256-1K | Typical use, balanced |
| Large cache | 1K-10K | Heavy caching needs |
| Huge cache | 10K+ | Data warehousing, analytics |

**Rule of Thumb**: 
Set capacity to ~70% of your working set size for good hit rates.

---

## ⚙️ Performance Tuning

### Scenario 1: High Hit Rate (>90%)
```cpp
// Increase capacity for more items
LRUCache<std::string, int> cache(10000);  // Large capacity
```

### Scenario 2: Single-Threaded Performance
```cpp
// Use read-write lock variant if available
// Or: minimize lock contention with batching
```

### Scenario 3: Multi-Threaded High Contention
```cpp
// Consider partitioned cache (multiple smaller caches)
std::vector<LRUCache<int, int>> caches(num_threads);
// Each thread uses caches[thread_id]
```

### Scenario 4: Memory Constrained
```cpp
// Use smaller value types or compression
LRUCache<int, uint32_t> cache(1000);  // Smaller values
```

---

## 🐛 Debugging Tips

### Check if Cache is Working

```cpp
auto [size, capacity] = cache.stats();
std::cout << "Cache: " << size << "/" << capacity << "\n";
```

### Verify LRU Eviction

```cpp
LRUCache<int, int> cache(3);

cache.put(1, 10);
cache.put(2, 20);
cache.put(3, 30);

// Access 1 to make it MRU
cache.get(1);

// Add 4, should evict 2 (LRU)
cache.put(4, 40);

if (!cache.contains(2)) {
    std::cout << "✓ LRU eviction working correctly\n";
}
```

### Monitor Performance

```cpp
auto start = std::chrono::high_resolution_clock::now();
for (int i = 0; i < 100000; i++) {
    cache.put(i, i);
}
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
    std::chrono::high_resolution_clock::now() - start
);
std::cout << "Time: " << duration.count() / 100000.0 << " µs/op\n";
```

---

## 🚨 Common Mistakes & How to Avoid

### Mistake 1: Forgetting to Handle Exceptions

```cpp
// ❌ Wrong
int val = cache.get("key");  // Throws if not found!

// ✅ Correct
int val = cache.get_or_default("key", default_value);
```

### Mistake 2: Assuming Cache Never Fills

```cpp
// ❌ Wrong
for (int i = 0; i < 1000000; i++) {
    cache.put(i, i);  // Cache silently evicts LRU items
    assert(cache.contains(i));  // May fail!
}

// ✅ Correct
for (int i = 0; i < 1000000; i++) {
    cache.put(i, i);
    // Cache behavior is correct - keeps most recent items
}
```

### Mistake 3: Not Considering Thread Safety

```cpp
// ❌ May have issues
auto it = cache.begin();

// ✅ Correct - use public API
bool exists = cache.contains(key);
```

### Mistake 4: Ignoring Performance Requirements

```cpp
// ❌ Might be too slow
LRUCache<std::string, HugeObject> cache(100);  // Small capacity

// ✅ Better - right-size the cache
LRUCache<std::string, HugeObject> cache(1000);  // Appropriate capacity
```

---

## 📈 Monitoring & Observation

### Key Metrics

```cpp
struct CacheMetrics {
    double hit_rate;           // % of successful gets
    double avg_latency;        // Average operation time
    int capacity_utilization;  // % of capacity used
};
```

### Collecting Metrics

```cpp
auto [size, capacity] = cache.stats();

// Hit rate = successful_gets / total_gets
// Latency = total_time / operation_count
// Utilization = size / capacity * 100
```

---

## 🎓 Learning Path

1. **Beginner** → Start with QUICK_REFERENCE.md (5 min)
2. **Intermediate** → Read ARCHITECTURE.md (15 min)
3. **Advanced** → Study BENCHMARKS.md (10 min)
4. **Expert** → Analyze source code (30 min)
5. **Master** → Extend with custom eviction policies

---

## 🆘 Getting Help

### Questions About Usage?
→ See example_usage.cpp for practical examples

### Want to Understand Design?
→ Read ARCHITECTURE.md for detailed explanations

### Need Performance Info?
→ Check BENCHMARKS.md with real numbers

### Stuck on Something?
→ Look at test_lru_cache.cpp for test patterns

---

## ✅ Checklist: Ready to Use

- [ ] Built the project successfully
- [ ] All tests passed
- [ ] Examples run without errors
- [ ] Header file integrated in your project
- [ ] Compiler supports C++17
- [ ] Thread support enabled (with -pthread on Linux)
- [ ] Capacity chosen for your use case
- [ ] Error handling implemented (try/catch or get_or_default)

---

## 🎉 You're Ready!

You now have a production-grade LRU cache ready for deployment.

**Next Steps:**
1. Clone/copy the project
2. Build with provided build scripts
3. Run tests to verify
4. Integrate into your codebase
5. Enjoy O(1) performance! 🚀

---

**Questions?** See PROJECT_SUMMARY.md for full feature list.  
**Want details?** See ARCHITECTURE.md for design decisions.  
**Need speed?** See BENCHMARKS.md for performance data.  

Happy caching! 🎯
