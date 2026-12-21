#include "resonance/format.hpp"

#include "resonance/random.hpp"

#include <algorithm>
#include <array>
#include <benchmark/benchmark.h>
#include <format>
#include <ranges>
#include <string>

namespace {

struct[[= rsv::Debug {}]] Point {
    double x;
    double y;
};

struct[[= rsv::Debug {}]] Square {
    std::array<Point, 4> pts {};
    double side_length {};
};

constexpr auto num_elements = 10'000UZ;

auto const point_data = [] {
    std::array<Point, num_elements> arr {};
    std::ranges::generate(
        arr, [] { return Point { rsv::gen_num(0.0, 100.0), rsv::gen_num(0.0, 100.0) }; });
    return arr;
}();

} // namespace

auto bm_format_simple_struct(benchmark::State& state) -> void {
    for (auto _ : state) {
        std::string s {};
        for (auto const& point : point_data) {
            s = std::format("{}", point);
            benchmark::DoNotOptimize(s);
        }
    }
    state.SetItemsProcessed(state.iterations() * point_data.size());
}

BENCHMARK(bm_format_simple_struct);

// auto bm_format_complex_struct(benchmark::State& state) -> void {}
