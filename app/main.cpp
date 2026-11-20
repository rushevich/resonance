#include "resonance/format.hpp"
#include "resonance/layout.hpp"

#include <print>

struct[[= rsv::debug { .indent_width = 2 }]] A {
    int x;
    int y;
};

struct[[= rsv::debug {}]] B {
    A a;
    int x;
};

int main() {
    A a { .x = 1, .y = 2 };
    B b { .a = a, .x = 5 };

    std::println("pretty:\n{:#}\ncompact: {}", a, a);
    std::println("pretty:\n{:#}\ncompact: {}", b, b);

    struct Bad {
        short x {};
        int y {};
        char c {};
        int* z {};
    };

    ANALYZE(Bad);
}
