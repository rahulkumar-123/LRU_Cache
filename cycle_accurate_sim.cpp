#include "lru_cache.hpp"
#include <cstdint>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Constants
const int L1_HIT_PENALTY = 1;
const int RAM_MISS_PENALTY = 100;

struct CacheLine {
  bool valid;
  bool dirty;
  uint64_t tag;
  int data;
};

// A memory request from the CPU
struct Request {
  int id;
  int key;
  bool is_done = false;
  int data = -1;
};

// Miss Status Holding Register
struct MSHR_Entry {
  Request *req;
  int cycles_remaining;
};

class CycleAccurateCache {
private:
  uint64_t current_tick = 0;

  LRUCache<int, CacheLine> data_store;

  queue<Request *> pending_requests;
  vector<MSHR_Entry> mshr_queue;

public:
  CycleAccurateCache(int capacity = 2) : data_store(capacity) {}

  void add_request(Request *req) { pending_requests.push(req); }

  void tick(bool verbose = true) {
    current_tick++;
    if (verbose)
      cout << "[Tick " << current_tick << "] Start processing..." << endl;

    // 1. Process MSHR
    for (auto it = mshr_queue.begin(); it != mshr_queue.end();) {
      it->cycles_remaining--;
      if (it->cycles_remaining <= 0) {
        // Data has arrived from RAM!
        if (verbose)
          cout << "  -> RAM Fetch complete for Request ID " << it->req->id
               << ". Data loaded into Cache." << endl;

        // Save to cache
        CacheLine line = {true, false, (uint64_t)it->req->key,
                          it->req->key * 10}; // Fake RAM data
        data_store.put(it->req->key, line);

        // Complete the request
        it->req->data = line.data;
        it->req->is_done = true;

        // Remove from MSHR
        it = mshr_queue.erase(it);
      } else {
        ++it;
      }
    }

    // 2. Process incoming requests
    while (!pending_requests.empty()) {
      Request *req = pending_requests.front();
      pending_requests.pop();

      if (verbose)
        cout << "  -> CPU querying Cache for Request ID " << req->id << " (Key "
             << req->key << ")" << endl;

      CacheLine dummy = {false, false, 0, -1};
      CacheLine result = data_store.get_or_default(req->key, dummy);

      if (result.valid) {
        // L1 Hit!
        if (verbose)
          cout << "     * L1 HIT! (1 cycle delay)" << endl;
        req->data = result.data;
        req->is_done = true; // In a perfect sim, we'd add this to a "hit
                             // completion queue" for 1 cycle.
      } else {
        // Cache Miss! Send to MSHR
        if (verbose)
          cout << "     * L1 MISS! Sending to MSHR (RAM delay of "
               << RAM_MISS_PENALTY << " cycles)." << endl;
        mshr_queue.push_back({req, RAM_MISS_PENALTY});
      }
    }

    if (verbose)
      cout << "[Tick " << current_tick << "] End." << endl << endl;
  }

  void triage_report() {
    auto stats = data_store.get_stats();
    int total_accesses = stats.hits + stats.misses;
    float miss_rate = total_accesses > 0
                          ? ((float)stats.misses / total_accesses) * 100.0f
                          : 0.0f;

    cout << "\n===========================================" << endl;
    cout << "=== RTL-Model Performance Triage Report ===" << endl;
    cout << "===========================================" << endl;
    cout << "Total Cache Accesses : " << total_accesses << endl;
    cout << "Cache Hits           : " << stats.hits << endl;
    cout << "Cache Misses         : " << stats.misses << endl;
    cout << "Cache Miss Rate      : " << miss_rate << "%" << endl;
    cout << "Evictions (Overflow) : " << stats.evictions << endl;
    cout << "Working Set Size     : " << stats.size << " / " << stats.capacity
         << endl;
    cout << "===========================================" << endl;
  }
};

int main() {
  CycleAccurateCache cache;

  // Create 4 simultaneous requests from the CPU
  Request r1 = {1, 42, false, -1}; // Miss -> MSHR
  Request r2 = {2, 99, false, -1}; // Miss -> MSHR
  Request r3 = {3, 42, false, -1}; // Miss -> MSHR (Fetching same address)
  Request r4 = {4, 77, false, -1}; // Miss -> MSHR

  // 4 requests hit the cache at the EXACT same time
  cache.add_request(&r1);
  cache.add_request(&r2);
  cache.add_request(&r3);
  cache.add_request(&r4);

  cout << "=== SIMULATION START ===" << endl;

  // Simulate first 3 ticks to show structural hazards and MSHR queuing
  for (int i = 0; i < 3; i++) {
    cache.tick();
  }

  cout
      << "\n... Fast forwarding simulator to Tick 100 (waiting on RAM) ...\n\n";
  for (int i = 3; i < 99; i++) {
    cache.tick(false); // run quietly
  }

  // Tick 100 - 102 to see the RAM data arrive
  for (int i = 99; i < 103; i++) {
    cache.tick();
  }

  cache.triage_report();

  return 0;
}
