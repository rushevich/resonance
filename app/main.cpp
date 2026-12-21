#include "resonance/format.hpp"
#include "resonance/layout.hpp"

#include <print>

struct[[= rsv::Debug { .indent_width = 2 }]] A {
    int x;
    int y;
};

struct[[= rsv::Debug {}]] B {
    A a;
    int x;
};

auto main() -> int {
    A const a { .x = 1, .y = 2 };
    B const b { .a = a, .x = 5 };

    std::println("pretty:\n{:#}\ncompact: {}", a, a);
    std::println("pretty:\n{:#}\ncompact: {}", b, b);

    struct Bad {
        short x {};
        int y {};
        char c {};
        int* z {};
    };

    RESONANCE_ANALYZE(Bad);
    return 0;
}
