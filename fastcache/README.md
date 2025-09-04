# fastcache — High‑Performance In‑Memory Cache (LRU/LFU/MRU)

C++17 cache library with thread‑safe LRU, LFU, and MRU eviction, simple persistence, CLI, tests, and benchmarks. Built to showcase OS/concurrency, memory management, and design patterns for an SDE‑1 resume.

## Features
- Policies: LRU, LFU, MRU
- Thread safety with readers–writers locks
- O(1) average `get/put/erase` for LRU/MRU; O(1) average for LFU with freq buckets
- Persistence: atomic snapshot save/load (`.fcdb`)
- CLI: interactive `GET/SET/DEL/SIZE/CAP/SAVE/LOAD`
- Benchmarks and minimal tests
- CMake project, header/library split

## Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
```

## Run CLI
```bash
./fastcache_cli --policy=lru --capacity=100000 --persist=state.fcdb
SET k1 v1
GET k1
SIZE
SAVE
EXIT
```

Policies: `--policy=lru|lfu|mru`. Persistence is optional. If provided, the cache auto-loads on start and can `SAVE` on demand.

## Library API
`ICache` for `std::string` keys/values:
- `bool get(const std::string&, std::string&)`
- `void put(const std::string&, const std::string&)`
- `bool erase(const std::string&)`
- `size_t size() const`, `size_t capacity() const`
- `std::string name() const`
- `std::vector<std::pair<std::string,std::string>> snapshot() const`
- `void bulkLoad(const std::vector<std::pair<std::string,std::string>>& kvs)`

## Complexity
- LRU/MRU: `get`/`put`/`erase` amortized O(1) via hash map + intrusive list.
- LFU: `get`/`put` amortized O(1) with key→{val,freq,node} and freq→order list, tracking `minFreq`.

## Benchmarks
Synthetic throughput test in `benchmarks/bench.cpp` using `std::chrono`:
```bash
./bench --policy lru --capacity 1000000 --ops 2000000 --reads 0.8
```
Emits ops/s for mixed read/write workloads and each policy. Run with `Release` build.

## Tests
```bash
./tests
```

## Design Notes
- Thread safety via `std::shared_mutex`: shared for `get`, unique for mutations.
- LFU keeps `minFreq` and recycles nodes aggressively.
- Persistence uses newline‑delimited `key\tvalue` format with escaping. Atomic write: temp file then rename.
- CLI parses args and reads commands from stdin, suitable for piping.

## Resume Bullets
- Implemented LRU/LFU/MRU caches with lock‑aware O(1) operations; achieved high ops/s on million‑key workloads.
- Built persistence and crash‑safe atomic snapshots; added interactive CLI for quick testing.
- Wrote benchmarks and tests; packaged with CMake + CI‑ready structure.
