#pragma once
#include <string>
#include <vector>
#include <utility>
#include "Cache.h"

namespace persistence {
bool save_atomic(const std::string& path, const std::vector<std::pair<std::string,std::string>>& kvs);
bool load(const std::string& path, std::vector<std::pair<std::string,std::string>>& kvs);
}
