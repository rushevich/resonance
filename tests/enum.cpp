#include "resonance/enum.hpp"

#include <array>
#include <cstddef>
#include <gtest/gtest.h>
#include <string_view>

using namespace rsv;

namespace {

enum class TestEnum : int { zero = 0, one = 1, two = 2, three = 3 };

enum class TestEnumEmpty {};

using Traits = EnumTraits<TestEnum>;
using EmptyTraits = EnumTraits<TestEnumEmpty>;

constexpr std::array<std::string_view, Traits::count_v> strs { "zero", "one", "two", "three" };

} // namespace

TEST(EnumTests, CountEnum) {
    ASSERT_EQ(Traits::count_v, 4);
    ASSERT_EQ(EmptyTraits::count_v, 0);
}

TEST(EnumTests, EnumValues) {
    for (std::size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(static_cast<TestEnum>(i++), e);
    }
    ASSERT_TRUE(EmptyTraits::enum_values_v.empty());
}

TEST(EnumTests, IntegralValues) {
    for (std::size_t i {}; auto e : Traits::integral_values_v) {
        ASSERT_EQ(i++, static_cast<std::size_t>(e));
    }
    ASSERT_TRUE(EmptyTraits::enum_values_v.empty());
}

TEST(EnumTests, EnumNames) {
    for (std::size_t i {}; auto s : Traits::names_v) {
        ASSERT_EQ(s, strs[i++]);
    }
    ASSERT_TRUE(EmptyTraits::names_v.empty());
}

TEST(EnumTests, ToString) {
    for (std::size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(to_string(e), strs[i++]);
    }
}

TEST(EnumTests, FromString) {
    for (std::size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(from_string<TestEnum>(strs[i++]), e);
    }
}

TEST(EnumTests, IndexOf) {
    for (std::size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(i++, index_of<TestEnum>(e));
    }
}

TEST(EnumTests, FromIndex) {
    for (std::size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(from_index<TestEnum>(i++), e);
    }
}

TEST(EnumTests, MinMax) {
    ASSERT_EQ(Traits::min_v, 0);
    ASSERT_EQ(Traits::max_v, 3);
}

TEST(EnumTests, EnumVisit) {
    auto const t = TestEnum::one;
    int const v = enum_visit(VisitorSet { [](EnumTag<TestEnum::zero>) { return 0; },
                                          [](EnumTag<TestEnum::one>) { return 1; },
                                          [](EnumTag<TestEnum::two>) { return 2; },
                                          [](EnumTag<TestEnum::three>) { return 3; } },
                             t);
    ASSERT_EQ(v, EnumTraits<TestEnum>::integral_values_v[index_of<TestEnum>(t)]);
}

TEST(EnumTests, EnumForEach) {
    enum class PriorityLevel {
        HIGH,
        MEDIUM,
        LOW,
    };

    std::vector<std::string_view> levels;
    for_each<PriorityLevel>([&](PriorityLevel prio) { levels.push_back(to_string(prio)); });
    assert(levels[0] == "HIGH");
    assert(levels[1] == "MEDIUM");
    assert(levels[2] == "LOW");
}
