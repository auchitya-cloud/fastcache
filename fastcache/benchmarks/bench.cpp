#include "fastcache/Cache.h"
#include "fastcache/LRUCache.h"
#include "fastcache/LFUCache.h"
#include "fastcache/MRUCache.h"
#include <iostream>
#include <memory>
#include <random>
#include <chrono>
#include <string>

static std::unique_ptr<ICache> make_cache(const std::string& policy, size_t cap) {
    if (policy == "lru") return std::make_unique<LRUCache>(cap);
    if (policy == "lfu") return std::make_unique<LFUCache>(cap);
    if (policy == "mru") return std::make_unique<MRUCache>(cap);
    return std::make_unique<LRUCache>(cap);
}

int main(int argc, char** argv) {
    std::string policy = "lru";
    size_t capacity = 100000;
    size_t ops = 1000000;
    double reads = 0.8;
    for (int i=1;i<argc;i++) {
        std::string a = argv[i];
        if (a == "--policy" && i+1 < argc) policy = argv[++i];
        else if (a.rfind("--policy=",0)==0) policy = a.substr(9);
        else if (a == "--capacity" && i+1 < argc) capacity = std::stoull(argv[++i]);
        else if (a.rfind("--capacity=",0)==0) capacity = std::stoull(a.substr(11));
        else if (a == "--ops" && i+1 < argc) ops = std::stoull(argv[++i]);
        else if (a.rfind("--ops=",0)==0) ops = std::stoull(a.substr(6));
        else if (a == "--reads" && i+1 < argc) reads = std::stod(argv[++i]);
        else if (a.rfind("--reads=",0)==0) reads = std::stod(a.substr(8));
    }
    auto cache = make_cache(policy, capacity);
    std::mt19937_64 rng(123456);
    std::uniform_int_distribution<uint64_t> dist(0, capacity*2);
    size_t read_ops = 0, write_ops = 0, hits = 0, misses = 0;
    for (size_t i=0;i<capacity;i++) {
        std::string k = "k" + std::to_string(i);
        std::string v = "v" + std::to_string(i);
        cache->put(k, v);
    }
    auto start = std::chrono::steady_clock::now();
    for (size_t i=0;i<ops;i++) {
        double p = std::generate_canonical<double, 10>(rng);
        if (p < reads) {
            std::string k = "k" + std::to_string(dist(rng));
            std::string v;
            if (cache->get(k, v)) hits++; else misses++;
            read_ops++;
        } else {
            std::string k = "k" + std::to_string(dist(rng));
            std::string v = "v" + std::to_string(dist(rng));
            cache->put(k, v);
            write_ops++;
        }
    }
    auto end = std::chrono::steady_clock::now();
    double sec = std::chrono::duration<double>(end-start).count();
    double tputs = ops / sec;
    std::cout << "policy=" << policy
              << " capacity=" << capacity
              << " ops=" << ops
              << " reads=" << read_ops
              << " writes=" << write_ops
              << " hits=" << hits
              << " misses=" << misses
              << " hitrate=" << (read_ops? (double)hits/read_ops : 0.0)
              << " sec=" << sec
              << " ops_per_sec=" << tputs
              << "\n";
    return 0;
}
