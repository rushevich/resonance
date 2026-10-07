#ifndef RESONANCE_ENUM_HPP
#define RESONANCE_ENUM_HPP

/*
  enum.hpp
  Provides a wealth of functionalities for ergonomic work with enumerations (scoped and c-style)
  the enum_traits contains compile-time enum-type information that is characteristic to the enum,
  such as expanse, count, static arrays for accessing string representations, and more. Also
  contains runtime functions for computing common operations, such as enum to string, index of enum,
  enum from string, and even a visitor-like function (see std::visit) for enums.
 */

#include "concepts.hpp"

#include <algorithm>
#include <cstddef>
#include <format>
#include <meta>
#include <ranges>
#include <string_view>
#include <utility>

namespace rsv {

/*
  class enum_traits
  Object that, when instantiated for an enum that fulfills the cEnum concept (just has to be an
  enum), provides compile-time information for that given enum.
  Information is stored as static objects suffixed with ’_v’, and can be simply accessed as such:
  enum_traits<MyEnumType>::some_trait_v;

  Additionally, the underlying type can be accessed simply through the enum_traits::underlying_type
  alias
 */
template <cEnum E> class enum_traits {
private:
    static consteval auto meta_enum_array() { return define_static_array(enumerators_of(^^E)); }

    static consteval auto count() { return enums_v.size(); }

    static consteval auto integral_values() {
        std::array<underlying_type, count_v> values {};
        indexed_for_each<E>([&values]<auto r, size_t idx> consteval {
            values[idx] = static_cast<underlying_type>(([:constant_of(r):]));
        });
        return values;
    }

    static consteval auto enum_values() {
        std::array<E, count_v> values {};
        indexed_for_each<E>(
            [&values]<auto r, size_t idx> consteval { values[idx] = [:constant_of(r):]; });
        return values;
    }

    static consteval auto names() {
        std::array<std::string_view, count_v> names {};
        indexed_for_each<E>(
            [&names]<auto r, size_t idx> consteval { names[idx] = identifier_of(r); });
        return names;
    }

    static consteval auto min() {
        auto min { std::numeric_limits<underlying_type>::max() };
        for_each<E>([&min]<auto r> consteval {
            min = std::min(min, std::to_underlying([:constant_of(r):]));
        });
        return min;
    }

    static consteval auto max() {
        auto max { std::numeric_limits<underlying_type>::min() };
        for_each<E>([&max]<auto r> consteval {
            max = std::max(max, std::to_underlying([:constant_of(r):]));
        });
        return max;
    }

public:
    using underlying_type = [:underlying_type(^^E):];

    static constexpr auto enums_v = meta_enum_array();

    static constexpr auto count_v = count();

    static constexpr auto integral_values_v = integral_values();
    static constexpr auto enum_values_v = enum_values();
    static constexpr auto names_v = names();
    static constexpr auto min_v = min();
    static constexpr auto max_v = max();
};

template <auto V> struct enum_tag {
    static constexpr auto value = V;

    constexpr operator decltype(V)() const { return value; }
};

namespace detail {
template <typename F> struct invalid_handler : F {
    F f;

    constexpr auto invoke_handler() const { return f; }
};

template <typename... Funcs> struct visitor_set : Funcs... {
    using Funcs::operator()...;
};

template <typename... Funcs> visitor_set(Funcs...) -> visitor_set<Funcs...>;

template <typename T> struct is_invalid_handler : std::false_type {};

template <typename... T> struct is_invalid_handler<invalid_handler<T...>> : std::true_type {};

template <typename T> inline constexpr bool is_invalid_handler_v = is_invalid_handler<T>::value;

template <cEnum E, typename... Funcs> constexpr auto validate_overloads(Funcs&&... fs) {
    static_assert((0 + ... + is_invalid_handler_v<std::remove_cvref_t<Funcs>>) == 1,
                  "enum_visit requires an invalid_handler candidate.");
    template for (constexpr auto e : enum_traits<E>::enum_values_v) {
        static_assert(std::is_invocable_v<visitor_set<Funcs...>, enum_tag<e>>,
                      "Overload missing from the set");
    }
    return visitor_set { std::forward<Funcs>(fs)... };
}

} // namespace detail

// Iterates over the enumerators_of corresponding to ’E’ and applies func to each of them
// Can access the value through the first template parameter
template <cEnum E, typename F> inline consteval auto for_each(F&& func) {
    template for (constexpr auto I : std::views::indices(enum_traits<E>::count_v)) {
        func.template operator()<enum_traits<E>::enums_v[I]>();
    }
}

// Iterates over the enumerators_of corresponding to ’E’ and applies func to each of them
// Can access the value through the first template parameter, and the index through the second
// template parameter
template <cEnum E, typename F> inline consteval auto indexed_for_each(F&& func) {
    template for (constexpr auto I : std::views::indices(enum_traits<E>::count_v)) {
        func.template operator()<enum_traits<E>::enums_v[I], I>();
    }
}

template <cEnum E, typename Arg = E> constexpr size_t index_of(Arg v) {
    constexpr auto table = [] consteval {
        static_assert(std::same_as<E, Arg> or std::same_as<std::string_view, Arg>);

        if constexpr (std::same_as<E, Arg>) {
            return enum_traits<E>::enum_values_v;
        } else {
            return enum_traits<E>::names_v;
        }
    }();
    for (size_t i {}; i < enum_traits<E>::count_v; ++i) {
        if (table[i] == v) {
            return i;
        }
    }
    std::unreachable();
}

// Returns the string representation of a passed in enum value
template <cEnum E> constexpr std::string_view to_string(E v) {
    return enum_traits<E>::names_v[index_of<E>(v)];
}

template <cEnum E> constexpr E from_string(std::string_view str) {
    return enum_traits<E>::enum_values_v[index_of<E>(str)];
}

template <cEnum E, typename I> constexpr E from_index(I i) {
    return enum_traits<E>::enum_values_v[i];
}

template <cEnum E, typename I>
    requires std::integral<I>
constexpr bool contains(I v) {
    static_assert(std::in_range<std::underlying_type_t<E>(v)>,
                  std::format("argument v is out of range of the enum's underlying type: {}",
                              identifier_of(underlying_type(^^E))));
    constexpr auto table = enum_traits<E>::integral_values_v;
    for (auto i : table) {
        if (i == v) {
            return true;
        }
    }
    return false;
}

template <typename F> constexpr auto on_invalid(F&& f) {
    return detail::invalid_handler<F> { f };
}

template <cEnum E, typename... Funcs> constexpr auto enum_visit(E v, Funcs&&... set) {
    auto visitor_set = validate_overloads<E, Funcs...>(std::forward<Funcs>(set)...);
    template for (constexpr auto e : enum_traits<E>::enum_values_v) {
        if (e == v) {
            return visitor_set(enum_tag<e> {});
        }
    }
    return visitor_set.invoke_handler()(v);
}
} // namespace rsv
#endif
