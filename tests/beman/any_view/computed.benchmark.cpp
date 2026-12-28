// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "detail/computed.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <vector>

constexpr auto max_size = 1 << 18;

template <class ValueT>
void read_computed(benchmark::State& state) {
    const std::vector<ValueT> source(static_cast<std::size_t>(state.range(0)));

    for (auto _ : state) {
        for (ValueT value : computed::get_values(source)) {
            benchmark::DoNotOptimize(value);
        }
    }
}

static void BM_computed_int(benchmark::State& state) { read_computed<int>(state); }

static void BM_computed_double(benchmark::State& state) { read_computed<double>(state); }

static void BM_computed_iota(benchmark::State& state) {
    const auto size = static_cast<int>(state.range(0));

    for (auto _ : state) {
        for (int value : computed::get_iota(size)) {
            benchmark::DoNotOptimize(value);
        }
    }
}

BENCHMARK(BM_computed_int)->RangeMultiplier(2)->Range(1 << 10, max_size);
BENCHMARK(BM_computed_double)->RangeMultiplier(2)->Range(1 << 10, max_size);
BENCHMARK(BM_computed_iota)->RangeMultiplier(2)->Range(1 << 10, max_size);

BENCHMARK_MAIN();
