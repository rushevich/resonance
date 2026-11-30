#include "resonance/structs.hpp"

#include <cassert>
#include <gtest/gtest.h>
#include <print>

using namespace rsv;

#define SUITE StructTests

TEST(SUITE, EqualitySimple) {
    struct[[= eq {}]] Simple {
        int x {};
        int y {};
    };
    Simple a { .x = 5, .y = 5 }, b { .x = 5, .y = 5 };

    ASSERT_TRUE(a == b);
    ASSERT_FALSE(a != b);

    Simple c { .x = 0, .y = 5 };
    ASSERT_TRUE(a != c);
    ASSERT_FALSE(a == c);
}

TEST(SUITE, EqualityNestedSTDTypes) {
    struct[[= eq {}]] Person {
        std::string name {};
        std::vector<std::string> friends_names {};
        int age {};
    };

    Person jeff { .name = "Jeff", .friends_names = { "Avery", "Oliver" }, .age = 20 };
    Person jeff_doppelganger = jeff;

    ASSERT_TRUE(jeff == jeff_doppelganger);
    ASSERT_FALSE(jeff != jeff_doppelganger);

    Person alex { .name = "Alex", .friends_names = { /* no friends :( */ }, .age = 18 };
    ASSERT_TRUE(jeff != alex);
    ASSERT_FALSE(jeff == alex);
}

TEST(SUITE, EqualityNestedEQAnnotatedTypes) {
    struct[[= eq {}]] MatryoshkaInner {
        int height {};
        int cuteness {};
    };

    /* Ignore the fact that this nesting is not actually correct to real matryoshkas... */
    struct[[= eq {}]] MatryoshkaOuter {
        std::array<MatryoshkaInner, 5> nested {};
    };

    MatryoshkaOuter grandma { .nested = {
                                  MatryoshkaInner { .height = 1, .cuteness = 10 },
                                  MatryoshkaInner { .height = 2, .cuteness = 5 },
                                  MatryoshkaInner { .height = 3, .cuteness = 4 },
                                  MatryoshkaInner { .height = 4, .cuteness = 100 },
                                  MatryoshkaInner { .height = 100, .cuteness = 0 },
                              } };

    MatryoshkaOuter doppelganger = grandma;

    /* Currently not functional */
    // ASSERT_TRUE(grandma == doppelganger);
    // ASSERT_FALSE(grandma != doppelganger);
}
