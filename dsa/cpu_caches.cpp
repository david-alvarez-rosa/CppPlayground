#include <benchmark/benchmark.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <list>
#include <random>
#include <vector>

namespace {

auto BM_Step(benchmark::State& state) -> void {
  const auto K = state.range(0);
  auto array = std::vector<std::uint32_t>(64 * 1024 * 1024);
  for (auto _ : state) {
    for (auto i = std::size_t{0}; i < array.size(); i += K) {
      array[i] *= 3;
    }
    benchmark::ClobberMemory();
  }
}

auto BM_Size(benchmark::State& state) -> void {
  auto list = std::list<std::uint32_t>(state.range(0) * 1024 / 32);
  std::ranges::generate(list, std::mt19937{42});
  list.sort();
  for (auto _ : state) {
    for (auto& value : list) {
      benchmark::DoNotOptimize(value);
    }
  }
}

}  // namespace

BENCHMARK(BM_Step)
    ->RangeMultiplier(2)
    ->Range(1, 1024)
    ->Threads(4)
    ->UseRealTime()
    ->Unit(benchmark::kMillisecond);
BENCHMARK(BM_Size)->RangeMultiplier(2)->Range(4, 512 * 1024);
