cmake_minimum_required(VERSION 3.14)
project(fastcache LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(fastcache
  src/LRUCache.cpp
  src/LFUCache.cpp
  src/MRUCache.cpp
  src/Persistence.cpp
)

target_include_directories(fastcache PUBLIC include)
find_package(Threads REQUIRED)
target_link_libraries(fastcache PUBLIC Threads::Threads)

add_executable(fastcache_cli src/main.cpp)
target_link_libraries(fastcache_cli PRIVATE fastcache)

add_executable(bench benchmarks/bench.cpp)
target_link_libraries(bench PRIVATE fastcache)

add_executable(tests tests/test_basic.cpp)
target_link_libraries(tests PRIVATE fastcache)
