#include "resonance/enum.hpp"

#include <gtest/gtest.h>

#include <cassert>
#include <print>

using namespace rsv;

namespace {
enum class TestEnum : int {
    zero = 0,
    one = 1,
    two = 2,
    three = 3
};

enum class TestEnumEmpty {
};

using Traits = enum_traits<TestEnum>;
using EmptyTraits = enum_traits<TestEnumEmpty>;

constexpr std::array<std::string_view, Traits::count_v> strs { "zero", "one", "two", "three" };
} // namespace

TEST(EnumTests, CountEnum) {
    ASSERT_EQ(Traits::count_v, 4);
    ASSERT_EQ(EmptyTraits::count_v, 0);
}

TEST(EnumTests, EnumValues) {
    for (size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(static_cast<TestEnum>(i++), e);
    }
    ASSERT_TRUE(EmptyTraits::enum_values_v.empty());
}

TEST(EnumTests, IntegralValues) {
    for (size_t i {}; auto e : Traits::integral_values_v) {
        ASSERT_EQ(i++, e);
    }
    ASSERT_TRUE(EmptyTraits::enum_values_v.empty());
}

TEST(EnumTests, EnumNames) {
    for (size_t i {}; auto s : Traits::names_v) {
        ASSERT_EQ(s, strs[i++]);
    }
    ASSERT_TRUE(EmptyTraits::names_v.empty());
}

TEST(EnumTests, ToString) {
    for (size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(to_string(e), strs[i++]);
    }
}

TEST(EnumTests, FromString) {
    for (size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(from_string<TestEnum>(strs[i++]), e);
    }
}

TEST(EnumTests, IndexOf) {
    for (size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(i++, index_of<TestEnum>(e));
    }
}

TEST(EnumTests, FromIndex) {
    for (size_t i {}; auto e : Traits::enum_values_v) {
        ASSERT_EQ(from_index<TestEnum>(i++), e);
    }
}

TEST(EnumTests, MinMax) {
    ASSERT_EQ(Traits::min_v, 0);
    ASSERT_EQ(Traits::max_v, 3);
}

TEST(EnumTests, EnumVisit) {
    auto t = TestEnum::one;
    int v = enum_visit(
        t,
        [](enum_tag<TestEnum::zero>) { return 0; },
        [](enum_tag<TestEnum::one>) { return 1; },
        [](enum_tag<TestEnum::two>) { return 2; },
        [](enum_tag<TestEnum::three>) { return 3; },
        on_invalid([]([[maybe_unused]] auto e) { return 42; }));
    ASSERT_EQ(v, enum_traits<TestEnum>::integral_values_v[index_of<TestEnum>(t)]);

    auto y = static_cast<TestEnum>(45);
    int u = enum_visit(
        y,
        [](enum_tag<TestEnum::zero>) { return 0; },
        [](enum_tag<TestEnum::one>) { return 1; },
        [](enum_tag<TestEnum::two>) { return 2; },
        [](enum_tag<TestEnum::three>) { return 3; },
        on_invalid([]([[maybe_unused]] auto e) { return -420; }));
    ASSERT_EQ(u, -420);
}
