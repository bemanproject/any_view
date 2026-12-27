// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include "detail/values.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

constexpr auto max_size = 1 << 18;

template <class ValueT>
void read_values(benchmark::State& state) {
    const std::vector<ValueT> source(static_cast<std::size_t>(state.range(0)));

    for (auto _ : state) {
        for (ValueT value : values::get_values(source)) {
            benchmark::DoNotOptimize(value);
        }
    }
}

static void BM_values_int(benchmark::State& state) { read_values<int>(state); }

static void BM_values_double(benchmark::State& state) { read_values<double>(state); }

static void BM_values_string_view(benchmark::State& state) { read_values<std::string_view>(state); }

static void BM_values_string(benchmark::State& state) {
    const std::vector<std::string> source(static_cast<std::size_t>(state.range(0)));

    for (auto _ : state) {
        for (std::string_view value : values::get_strings(source)) {
            benchmark::DoNotOptimize(value);
        }
    }
}

BENCHMARK(BM_values_int)->RangeMultiplier(2)->Range(1 << 10, max_size);
BENCHMARK(BM_values_double)->RangeMultiplier(2)->Range(1 << 10, max_size);
BENCHMARK(BM_values_string_view)->RangeMultiplier(2)->Range(1 << 10, max_size);
BENCHMARK(BM_values_string)->RangeMultiplier(2)->Range(1 << 10, max_size);

BENCHMARK_MAIN();
