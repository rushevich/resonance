#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <meta>
#include <print>
#include <ranges>
#include <type_traits>

template <typename T> consteval auto make_integer_seq_rfl(T N) {
    std::vector args { ^^T };
    for (T i {}; i < N; ++i) {
        args.push_back(std::meta::reflect_constant(i));
    }
    return substitute(^^std::integer_sequence, args);
}

template <typename T, T N> using make_integer_sequence = [:make_integer_seq_rfl<T>(N):];

int main() {
    {
        constexpr auto metaInt = ^^int;
        typename[:metaInt:] v = 5;
        std::println("Hello world, {}", v);
    }

    {
        typename[:^^char:] ch = 'c';
        std::println("Meta char {}", ch);
    }

    {
        // let’s see an example of a type only context
        using ProperSizedInt = /* there is an implicit typename here */
          [:sizeof(int) < sizeof(long) ? ^^long : ^^int:];
        ProperSizedInt v = 46;
        static_assert(std::is_same_v<decltype(v), long>);
    }

    struct S {
        unsigned i : 2, j : 6;
    };

    {
        constexpr auto member_number = [](int n) consteval {
            if (n == 0) {
                return ^^S::i;
            } else if (n == 1) {
                return ^^S::j;
            }
        };
        S s { 1, 2 };
        s.[:member_number(1):] = 3;
        s.[:member_number(0):] = 3;
        // s.[:member_number(3):] = 42; error: constexpr flows off end of function
        assert(s.i == 3);
    }

    {
        // nsdm
        constexpr auto member_named = [](std::string_view name) consteval {
            auto ctx = std::meta::access_context::current();
            for (std::meta::info field :
                 nonstatic_data_members_of(^^S, ctx)) { // adl resolves function call
                if (has_identifier(field) && identifier_of(field) == name) {
                    return field;
                }
            }
        };

        [[maybe_unused]] S s { 1, 2 };
        s.[:member_named("j"):] = 3;
    }

    consteval {
        constexpr std::array types = { ^^int, ^^float, ^^double };
        [[maybe_unused]] constexpr std::array sizes = [&] consteval {
            std::array<std::size_t, types.size()> r;
            std::ranges::transform(types, r.begin(), std::meta::size_of);
            return r;
        }();
    }

    consteval {
        constexpr auto r = substitute(^^std::vector,
                                      std::vector {
                                          ^^int });
        typename[:r:] dVec;
        std::vector<int> dv;
        static_assert(std::is_same_v<decltype(dVec), decltype(dv)>);
    }
    {
    }
    return 0;
}
