#include "fastcache/MRUCache.h"

MRUCache::MRUCache(size_t cap): cap_(cap) {}

bool MRUCache::get(const std::string& key, std::string& out) {
    std::unique_lock lock(mtx_);
    auto it = pos_.find(key);
    if (it == pos_.end()) return false;
    touch(it->second);
    out = lst_.front().second;
    return true;
}

void MRUCache::put(const std::string& key, const std::string& value) {
    std::unique_lock lock(mtx_);
    auto it = pos_.find(key);
    if (it != pos_.end()) {
        it->second->second = value;
        touch(it->second);
    } else {
        lst_.emplace_front(key, value);
        pos_[key] = lst_.begin();
        evict_if_needed();
    }
}

bool MRUCache::erase(const std::string& key) {
    std::unique_lock lock(mtx_);
    auto it = pos_.find(key);
    if (it == pos_.end()) return false;
    lst_.erase(it->second);
    pos_.erase(it);
    return true;
}

size_t MRUCache::size() const {
    std::shared_lock lock(mtx_);
    return pos_.size();
}

size_t MRUCache::capacity() const {
    return cap_;
}

std::string MRUCache::name() const {
    return "MRU";
}

std::vector<std::pair<std::string,std::string>> MRUCache::snapshot() const {
    std::shared_lock lock(mtx_);
    std::vector<std::pair<std::string,std::string>> v;
    v.reserve(pos_.size());
    for (auto& p : lst_) v.push_back(p);
    return v;
}

void MRUCache::bulkLoad(const std::vector<std::pair<std::string,std::string>>& kvs) {
    std::unique_lock lock(mtx_);
    lst_.clear();
    pos_.clear();
    for (auto& kv : kvs) {
        lst_.emplace_front(kv.first, kv.second);
        pos_[kv.first] = lst_.begin();
        evict_if_needed();
    }
}

void MRUCache::clear() {
    std::unique_lock lock(mtx_);
    lst_.clear();
    pos_.clear();
}

void MRUCache::touch(std::list<std::pair<std::string,std::string>>::iterator it) {
    auto kv = *it;
    lst_.erase(it);
    lst_.emplace_front(kv);
    pos_[kv.first] = lst_.begin();
}

void MRUCache::evict_if_needed() {
    while (pos_.size() > cap_) {
        auto front = lst_.front();
        pos_.erase(front.first);
        lst_.pop_front();
    }
}
