#include "fastcache/LRUCache.h"
#include "fastcache/LFUCache.h"
#include "fastcache/MRUCache.h"
#include "fastcache/Persistence.h"
#include <cassert>
#include <vector>
#include <string>

static void run_for(ICache& c) {
    std::string v;
    assert(!c.get("a", v));
    c.put("a","1");
    assert(c.get("a", v) && v=="1");
    c.put("b","2");
    c.put("c","3");
    assert(c.size()<=c.capacity());
    assert(c.erase("b"));
    assert(!c.erase("b"));
    auto snap = c.snapshot();
    ICache& ref = c;
    ref.clear();
    assert(c.size()==0);
    c.bulkLoad(snap);
    assert(c.get("a", v) && v=="1");
}

int main() {
    { LRUCache c(2); run_for(c); }
    { MRUCache c(2); run_for(c); }
    { LFUCache c(2); run_for(c); }
    std::vector<std::pair<std::string,std::string>> kvs = {{"x","10"},{"y","20"}};
    persistence::save_atomic("tmp.fcdb", kvs);
    std::vector<std::pair<std::string,std::string>> out;
    persistence::load("tmp.fcdb", out);
    assert(out.size()==2);
    return 0;
}
