#include <benchmark/benchmark.h>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>

#include "static_hash.h"

static std::vector<std::pair<std::string, std::string>>
make_kvs(size_t n, std::mt19937 &rng) {
  std::vector<size_t> idx(n);
  std::iota(idx.begin(), idx.end(), 0);
  std::shuffle(idx.begin(), idx.end(), rng);

  std::vector<std::pair<std::string, std::string>> kvs;
  kvs.reserve(n);
  for (size_t i = 0; i < n; ++i) {
    kvs.emplace_back("k" + std::to_string(idx[i]), "v" + std::to_string(idx[i]));
  }
  return kvs;
}

static void BM_StaticHashBuild(benchmark::State& state) {
  const size_t n = static_cast<size_t>(state.range(0));
  std::mt19937 rng{std::random_device{}()};

  for (auto _ : state) {
    state.PauseTiming();
    auto kvs = make_kvs(n, rng);
    state.ResumeTiming();

    StaticHash sh(kvs);
    benchmark::DoNotOptimize(sh);
    benchmark::ClobberMemory();
  }


  state.SetItemsProcessed(state.iterations() * static_cast<int64_t>(n));
  // state.SetComplexityN(n);
}
BENCHMARK(BM_StaticHashBuild)->Range(8, 1 << 16);


static void BM_StaticHashGet(benchmark::State& state) {
  const size_t n = static_cast<size_t>(state.range(0));
  std::mt19937 rng{std::random_device{}()};

  auto kvs = make_kvs(n, rng);
  StaticHash sh(kvs);

  std::vector<std::string> queries;
  queries.reserve(n);
  for (auto& [k, v] : kvs) queries.push_back(k);

  std::uniform_int_distribution<size_t> pick(0, n - 1);

  for (auto _ : state) {
    const std::string& q = queries[pick(rng)];
    auto res = sh.get(q);
    benchmark::DoNotOptimize(res);
  }

  state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_StaticHashGet)->Range(8, 1 << 16);

BENCHMARK_MAIN();
