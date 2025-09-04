#include "fastcache/LFUCache.h"

LFUCache::LFUCache(size_t cap): cap_(cap), minFreq_(0) {}

bool LFUCache::get(const std::string& key, std::string& out) {
    std::unique_lock lock(mtx_);
    auto it = data_.find(key);
    if (it == data_.end()) return false;
    out = it->second.value;
    touch(key);
    return true;
}

void LFUCache::put(const std::string& key, const std::string& value) {
    std::unique_lock lock(mtx_);
    if (cap_ == 0) return;
    auto it = data_.find(key);
    if (it != data_.end()) {
        it->second.value = value;
        touch(key);
    } else {
        evict_if_needed();
        buckets_[1].push_front(key);
        data_[key] = Node{value,1,buckets_[1].begin()};
        minFreq_ = 1;
    }
}

bool LFUCache::erase(const std::string& key) {
    std::unique_lock lock(mtx_);
    auto it = data_.find(key);
    if (it == data_.end()) return false;
    int f = it->second.freq;
    buckets_[f].erase(it->second.it);
    if (buckets_[f].empty()) {
        buckets_.erase(f);
        if (minFreq_ == f) {
            if (buckets_.empty()) minFreq_ = 0;
            else minFreq_ = buckets_.begin()->first;
        }
    }
    data_.erase(it);
    return true;
}

size_t LFUCache::size() const {
    std::shared_lock lock(mtx_);
    return data_.size();
}

size_t LFUCache::capacity() const {
    return cap_;
}

std::string LFUCache::name() const {
    return "LFU";
}

std::vector<std::pair<std::string,std::string>> LFUCache::snapshot() const {
    std::shared_lock lock(mtx_);
    std::vector<std::pair<std::string,std::string>> v;
    v.reserve(data_.size());
    for (auto& kv : data_) v.emplace_back(kv.first, kv.second.value);
    return v;
}

void LFUCache::bulkLoad(const std::vector<std::pair<std::string,std::string>>& kvs) {
    std::unique_lock lock(mtx_);
    data_.clear();
    buckets_.clear();
    minFreq_ = 0;
    for (auto& kv : kvs) {
        if (data_.size() >= cap_) break;
        buckets_[1].push_front(kv.first);
        data_[kv.first] = Node{kv.second,1,buckets_[1].begin()};
        minFreq_ = 1;
    }
}

void LFUCache::clear() {
    std::unique_lock lock(mtx_);
    data_.clear();
    buckets_.clear();
    minFreq_ = 0;
}

void LFUCache::touch(const std::string& key) {
    auto it = data_.find(key);
    int f = it->second.freq;
    buckets_[f].erase(it->second.it);
    if (buckets_[f].empty()) {
        buckets_.erase(f);
        if (minFreq_ == f) minFreq_++;
    }
    int nf = f + 1;
    buckets_[nf].push_front(key);
    it->second.freq = nf;
    it->second.it = buckets_[nf].begin();
}

void LFUCache::evict_if_needed() {
    if (data_.size() < cap_) return;
    int f = minFreq_;
    if (f == 0) return;
    auto& lst = buckets_[f];
    auto victim = lst.back();
    lst.pop_back();
    if (lst.empty()) {
        buckets_.erase(f);
    }
    data_.erase(victim);
}
