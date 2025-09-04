#include "fastcache/Cache.h"
#include "fastcache/LRUCache.h"
#include "fastcache/LFUCache.h"
#include "fastcache/MRUCache.h"
#include "fastcache/Persistence.h"
#include <iostream>
#include <memory>
#include <sstream>

static std::unique_ptr<ICache> make_cache(const std::string& policy, size_t cap) {
    if (policy == "lru") return std::make_unique<LRUCache>(cap);
    if (policy == "lfu") return std::make_unique<LFUCache>(cap);
    if (policy == "mru") return std::make_unique<MRUCache>(cap);
    return std::make_unique<LRUCache>(cap);
}

int main(int argc, char** argv) {
    std::string policy = "lru";
    size_t capacity = 1024;
    std::string persist;
    for (int i=1;i<argc;i++) {
        std::string a = argv[i];
        if (a == "--policy" && i+1 < argc) policy = argv[++i];
        else if (a.rfind("--policy=",0)==0) policy = a.substr(9);
        else if (a == "--capacity" && i+1 < argc) capacity = std::stoull(argv[++i]);
        else if (a.rfind("--capacity=",0)==0) capacity = std::stoull(a.substr(11));
        else if (a == "--persist" && i+1 < argc) persist = argv[++i];
        else if (a.rfind("--persist=",0)==0) persist = a.substr(10);
    }
    auto cache = make_cache(policy, capacity);
    if (!persist.empty()) {
        std::vector<std::pair<std::string,std::string>> kvs;
        if (persistence::load(persist, kvs)) cache->bulkLoad(kvs);
    }
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string cmd; iss >> cmd;
        if (cmd == "EXIT" || cmd == "quit") break;
        else if (cmd == "GET") {
            std::string k; iss >> k;
            std::string v;
            if (cache->get(k, v)) std::cout << v << "\n";
            else std::cout << "(nil)\n";
        } else if (cmd == "SET") {
            std::string k; iss >> k;
            std::string v; std::getline(iss, v);
            if (!v.empty() && v[0]==' ') v.erase(0,1);
            cache->put(k, v);
            std::cout << "OK\n";
        } else if (cmd == "DEL") {
            std::string k; iss >> k;
            std::cout << (cache->erase(k) ? 1 : 0) << "\n";
        } else if (cmd == "SIZE") {
            std::cout << cache->size() << "\n";
        } else if (cmd == "CAP") {
            std::cout << cache->capacity() << "\n";
        } else if (cmd == "SAVE") {
            if (persist.empty()) std::cout << "ERR no --persist\n";
            else {
                auto kvs = cache->snapshot();
                bool ok = persistence::save_atomic(persist, kvs);
                std::cout << (ok ? "OK\n" : "ERR\n");
            }
        } else if (cmd == "LOAD") {
            if (persist.empty()) std::cout << "ERR no --persist\n";
            else {
                std::vector<std::pair<std::string,std::string>> kvs;
                if (persistence::load(persist, kvs)) { cache->clear(); cache->bulkLoad(kvs); std::cout << "OK\n"; }
                else std::cout << "ERR\n";
            }
        } else {
            std::cout << "ERR\n";
        }
    }
    return 0;
}
