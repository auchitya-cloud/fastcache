#pragma once
#include "Cache.h"
#include <unordered_map>
#include <list>
#include <shared_mutex>

class MRUCache : public ICache {
public:
    explicit MRUCache(size_t cap);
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
    size_t cap_;
    mutable std::shared_mutex mtx_;
    std::list<std::pair<std::string,std::string>> lst_;
    std::unordered_map<std::string, std::list<std::pair<std::string,std::string>>::iterator> pos_;
    void touch(std::list<std::pair<std::string,std::string>>::iterator it);
    void evict_if_needed();
};
