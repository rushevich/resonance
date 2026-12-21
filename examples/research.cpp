#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <meta>
#include <print>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T> [[nodiscard]] consteval auto make_integer_seq_rfl(T n) -> std::meta::info {
    std::vector args { ^^T };
    for (T i {}; i < n; ++i) {
        args.push_back(std::meta::reflect_constant(i));
    }
    return std::meta::substitute(^^std::integer_sequence, args);
}

template <typename T, T N> using MakeIntegerSequence = [:make_integer_seq_rfl<T>(N):];

auto main() -> int {
    {
        constexpr auto meta_int = ^^int;
        typename[:meta_int:] v { 5 };
        std::println("Hello world, {}", v);
    }

    {
        typename[:^^char:] ch { 'c' };
        std::println("Meta char {}", ch);
    }

    {
        // Type-only context has an implicit typename.
        using ProperSizedInt = [:sizeof(int) < sizeof(long) ? ^^long : ^^int:];
        ProperSizedInt const v { 46 };
        static_assert(std::is_same_v<std::remove_const_t<decltype(v)>, long>);
    }

    struct S {
        unsigned i : 2, j : 6;
    };

    {
        constexpr auto member_number = [](int n) consteval {
            if (n == 0) {
                return ^^S::i;
            }
            if (n == 1) {
                return ^^S::j;
            }
            std::unreachable();
        };
        S s { 1, 2 };
        s.[:member_number(1):] = 3;
        s.[:member_number(0):] = 3;
        // s.[:member_number(3):] = 42; error: constexpr flows off end of function
        assert(s.i == 3);
    }

    {
        constexpr auto member_named = [](std::string_view name) consteval {
            auto ctx = std::meta::access_context::current();
            for (std::meta::info field : std::meta::nonstatic_data_members_of(^^S, ctx)) {
                if (std::meta::has_identifier(field) && std::meta::identifier_of(field) == name) {
                    return field;
                }
            }
            std::unreachable();
        };

        [[maybe_unused]] S s { 1, 2 };
        s.[:member_named("j"):] = 3;
    }

    consteval {
        constexpr std::array types { ^^int, ^^float, ^^double };
        [[maybe_unused]] constexpr std::array sizes = [&] consteval {
            std::array<std::size_t, types.size()> r {};
            std::ranges::transform(types, r.begin(), std::meta::size_of);
            return r;
        }();
    }

    consteval {
        constexpr auto r = std::meta::substitute(^^std::vector, std::vector {
                                                                    ^^int });
        typename[:r:] d_vec;
        std::vector<int> dv;
        static_assert(std::is_same_v<decltype(d_vec), decltype(dv)>);
    }

    return 0;
}
