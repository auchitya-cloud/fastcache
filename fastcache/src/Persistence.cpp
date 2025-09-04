#include "fastcache/Persistence.h"
#include <fstream>
#include <cstdio>

static std::string escape(const std::string& s) {
    std::string o;
    o.reserve(s.size()*1.1);
    for (char c : s) {
        if (c == '\\') { o += "\\\\"; }
        else if (c == '\t') { o += "\\t"; }
        else if (c == '\n') { o += "\\n"; }
        else { o += c; }
    }
    return o;
}

static std::string unescape(const std::string& s) {
    std::string o;
    o.reserve(s.size());
    for (size_t i=0;i<s.size();++i) {
        char c = s[i];
        if (c == '\\' && i+1 < s.size()) {
            char n = s[i+1];
            if (n == 't') { o += '\t'; i++; }
            else if (n == 'n') { o += '\n'; i++; }
            else if (n == '\\') { o += '\\'; i++; }
            else { o += c; }
        } else { o += c; }
    }
    return o;
}

bool persistence::save_atomic(const std::string& path, const std::vector<std::pair<std::string,std::string>>& kvs) {
    std::string tmp = path + ".tmp";
    std::ofstream f(tmp, std::ios::out | std::ios::trunc);
    if (!f) return false;
    for (auto& kv : kvs) {
        f << escape(kv.first) << "\t" << escape(kv.second) << "\n";
    }
    f.close();
    if (!f) return false;
#if defined(_WIN32)
    std::remove(path.c_str());
#endif
    int r = std::rename(tmp.c_str(), path.c_str());
    return r == 0;
}

bool persistence::load(const std::string& path, std::vector<std::pair<std::string,std::string>>& kvs) {
    std::ifstream f(path);
    if (!f) return false;
    std::string line;
    while (std::getline(f, line)) {
        auto pos = line.find('\t');
        if (pos == std::string::npos) continue;
        std::string k = unescape(line.substr(0, pos));
        std::string v = unescape(line.substr(pos+1));
        kvs.emplace_back(std::move(k), std::move(v));
    }
    return true;
}
