#include "resonance/enum.hpp"

#include "resonance/random.hpp"

#include <benchmark/benchmark.h>

#include <algorithm>
#include <array>
#include <ranges>

using rsv::enum_tag;
using rsv::visitor_set;

/* Anonymous namespace that we will use for details relevant to enum benchmarks */
namespace {
enum class Basic {
    a,
    b,
    c,
    d,
};

using rsv::enum_traits;
constexpr auto BasicEnumVisitor
    = visitor_set { []([[maybe_unused]] enum_tag<Basic::a> a) { return 100; },
                    []([[maybe_unused]] enum_tag<Basic::b> b) { return 69; },
                    []([[maybe_unused]] enum_tag<Basic::c> c) { return 1581; },
                    []([[maybe_unused]] enum_tag<Basic::d> d) { return 104914; } };

static constexpr auto NUM_ELEMENTS = 10'000UZ;

static auto BasicArray = [] {
    std::array<Basic, NUM_ELEMENTS> arr {};
    std::ranges::generate(arr, [] {
        return Basic { rsv::gen_int(enum_traits<Basic>::min_v, enum_traits<Basic>::max_v) };
    });
    return arr;
}();

auto BasicEnumSwitch(Basic b) {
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

void BM_enum_visit(benchmark::State& state) {
    for (auto _ : state) {
        for (Basic b : BasicArray) {
            auto val = rsv::enum_visit(BasicEnumVisitor, b);
            benchmark::DoNotOptimize(val);
        }
    }
    state.SetItemsProcessed(state.iterations() * BasicArray.size());
}

BENCHMARK(BM_enum_visit);

void BM_enum_switch(benchmark::State& state) {
    for (auto _ : state) {
        for (Basic b : BasicArray) {
            auto val = BasicEnumSwitch(b);
            benchmark::DoNotOptimize(val);
        }
    }
    state.SetItemsProcessed(state.iterations() * BasicArray.size());
}

BENCHMARK(BM_enum_switch);
