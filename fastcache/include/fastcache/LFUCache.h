#pragma once
#include "Cache.h"
#include <unordered_map>
#include <list>
#include <shared_mutex>

class LFUCache : public ICache {
public:
    explicit LFUCache(size_t cap);
    bool get(const std::string& key, std::string& out) override;
    void put(const std::string& key, const std::string& value) override;
    bool erase(const std::string& key) override;
    size_t size() const override;
    size_t capacity() const override;
    std::string name() const override;
    std::vector<std::pair<std::string,std::string>> snapshot() const override;
    void bulkLoad(const std::vector<std::pair<std::string,std::string>>& kvs) override;
    void clear() override;
private:
    struct Node { std::string value; int freq; std::list<std::string>::iterator it; };
    size_t cap_;
    mutable std::shared_mutex mtx_;
    std::unordered_map<std::string, Node> data_;
    std::unordered_map<int, std::list<std::string>> buckets_;
    int minFreq_;
    void touch(const std::string& key);
    void evict_if_needed();
};
