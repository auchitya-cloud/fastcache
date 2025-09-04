#pragma once
#include <string>
#include <vector>
#include <utility>

class ICache {
public:
    virtual ~ICache() = default;
    virtual bool get(const std::string& key, std::string& out) = 0;
    virtual void put(const std::string& key, const std::string& value) = 0;
    virtual bool erase(const std::string& key) = 0;
    virtual size_t size() const = 0;
    virtual size_t capacity() const = 0;
    virtual std::string name() const = 0;
    virtual std::vector<std::pair<std::string,std::string>> snapshot() const = 0;
    virtual void bulkLoad(const std::vector<std::pair<std::string,std::string>>& kvs) = 0;
    virtual void clear() = 0;
};
