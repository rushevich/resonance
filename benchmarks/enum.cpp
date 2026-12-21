#include "resonance/enum.hpp"

#include "resonance/random.hpp"

#include <algorithm>
#include <array>
#include <benchmark/benchmark.h>
#include <ranges>
#include <stdexcept>
#include <utility>

using rsv::EnumTag;
using rsv::EnumTraits;
using rsv::VisitorSet;

namespace {

enum class Basic {
    a,
    b,
    c,
    d,
};

constexpr auto basic_enum_visitor
    = VisitorSet { []([[maybe_unused]] EnumTag<Basic::a> tag) { return 100; },
                   []([[maybe_unused]] EnumTag<Basic::b> tag) { return 69; },
                   []([[maybe_unused]] EnumTag<Basic::c> tag) { return 1581; },
                   []([[maybe_unused]] EnumTag<Basic::d> tag) { return 104914; } };

constexpr auto num_elements = 10'000UZ;

auto const basic_array = [] {
    std::array<Basic, num_elements> arr {};
    std::ranges::generate(arr, [] {
        return Basic { rsv::gen_num(EnumTraits<Basic>::min_v, EnumTraits<Basic>::max_v) };
    });
    return arr;
}();

[[nodiscard]] auto basic_enum_switch(Basic b) -> int {
    switch (b) {
        using enum Basic;
    case a:
        return 100;
    case b:
        return 69;
    case c:
        return 1581;
    case d:
        return 104914;
    default:
        throw std::logic_error("Bad value passed");
    }
    std::unreachable();
}

} // namespace

auto bm_enum_visit(benchmark::State& state) -> void {
    for (auto _ : state) {
        for (Basic b : basic_array) {
            auto val = rsv::enum_visit(basic_enum_visitor, b);
            benchmark::DoNotOptimize(val);
        }
    }
    state.SetItemsProcessed(state.iterations() * basic_array.size());
}

BENCHMARK(bm_enum_visit);

auto bm_enum_switch(benchmark::State& state) -> void {
    for (auto _ : state) {
        for (Basic b : basic_array) {
            auto val = basic_enum_switch(b);
            benchmark::DoNotOptimize(val);
        }
    }
    state.SetItemsProcessed(state.iterations() * basic_array.size());
}

BENCHMARK(bm_enum_switch);
