#pragma once

#include "resonance/concepts.hpp"

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <format>
#include <limits>
#include <meta>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <utility>

namespace rsv {
namespace detail {

template <Enum E> using EnumUnderlying = [:std::meta::underlying_type(^^E):];

template <Enum E> [[nodiscard]] consteval auto meta_enum_array() {
    return std::define_static_array(std::meta::enumerators_of(^^E));
}

template <Enum E> [[nodiscard]] consteval auto integral_values()
    -> std::array<EnumUnderlying<E>, meta_enum_array<E>().size()> {
    constexpr auto enums = meta_enum_array<E>();
    std::array<EnumUnderlying<E>, enums.size()> values {};
    template for (constexpr auto i : std::views::indices(enums.size())) {
        values[i] = static_cast<EnumUnderlying<E>>([:std::meta::constant_of(enums[i]):]);
    }
    return values;
}

template <Enum E> [[nodiscard]] consteval auto enum_values()
    -> std::array<E, meta_enum_array<E>().size()> {
    constexpr auto enums = meta_enum_array<E>();
    std::array<E, enums.size()> values {};
    template for (constexpr auto i : std::views::indices(enums.size())) {
        values[i] = [:std::meta::constant_of(enums[i]):];
    }
    return values;
}

template <Enum E> [[nodiscard]] consteval auto names()
    -> std::array<std::string_view, meta_enum_array<E>().size()> {
    constexpr auto enums = meta_enum_array<E>();
    std::array<std::string_view, enums.size()> result {};
    template for (constexpr auto i : std::views::indices(enums.size())) {
        result[i] = std::meta::identifier_of(enums[i]);
    }
    return result;
}

template <Enum E> [[nodiscard]] consteval auto min_value() -> EnumUnderlying<E> {
    constexpr auto enums = meta_enum_array<E>();
    auto min_val { std::numeric_limits<EnumUnderlying<E>>::max() };
    template for (constexpr auto i : std::views::indices(enums.size())) {
        min_val = std::min(min_val, std::to_underlying([:std::meta::constant_of(enums[i]):]));
    }
    return min_val;
}

template <Enum E> [[nodiscard]] consteval auto max_value() -> EnumUnderlying<E> {
    constexpr auto enums = meta_enum_array<E>();
    auto max_val { std::numeric_limits<EnumUnderlying<E>>::min() };
    template for (constexpr auto i : std::views::indices(enums.size())) {
        max_val = std::max(max_val, std::to_underlying([:std::meta::constant_of(enums[i]):]));
    }
    return max_val;
}

} // namespace detail

/**
 * @brief Provides compile-time reflection metadata for an enumeration type.
 *
 * Exposes static traits suffixed with `_v` (e.g., `EnumTraits<MyEnum>::count_v`)
 * as well as the `UnderlyingType` alias.
 */
template <Enum E> class EnumTraits {
public:
    /// Underlying integral type of enum `E`.
    using UnderlyingType = [:std::meta::underlying_type(^^E):];

    /// Reflected `std::meta::info` objects for all enumerators in declaration order.
    static constexpr auto meta_enums_v = detail::meta_enum_array<E>();

    /// Total number of enumerators in `E`.
    static constexpr std::size_t count_v = meta_enums_v.size();

    /// Underlying integral values for all enumerators in declaration order.
    static constexpr auto integral_values_v = detail::integral_values<E>();

    /// Enumerator values of `E` in declaration order.
    static constexpr auto enum_values_v = detail::enum_values<E>();

    /// Identifier names (as `std::string_view`) of all enumerators in declaration order.
    static constexpr auto names_v = detail::names<E>();

    /// Minimum underlying integral value among all enumerators in `E`.
    static constexpr auto min_v = detail::min_value<E>();

    /// Maximum underlying integral value among all enumerators in `E`.
    static constexpr auto max_v = detail::max_value<E>();
};

/**
 * @brief Tag type carrying a compile-time enumerator value for overload disambiguation.
 */
template <auto V> struct EnumTag {
    static constexpr auto value = V;

    // Intentionally implicit to mirror std::integral_constant ergonomics.
    [[nodiscard]] constexpr operator decltype(V)() const noexcept { return value; }
};

namespace detail {

// Validates that Visitor provides an overload for every enumerator in E.
template <Enum E, typename Visitor> constexpr auto validate_overloads() -> void {
    template for (constexpr auto e : EnumTraits<E>::enum_values_v) {
        static_assert(std::is_invocable_v<Visitor, EnumTag<e>>, "Overload missing from the set");
    }
}

} // namespace detail

/**
 * @brief Overload set aggregating callable objects for use with `enum_visit`.
 */
template <typename... Funcs> struct VisitorSet : Funcs... {
    using Funcs::operator()...;
};

template <typename... Funcs> VisitorSet(Funcs...) -> VisitorSet<Funcs...>;

/**
 * @brief Iterates over the reflected enumerators of `E` at compile time.
 *
 * Each enumerator reflection is passed as a single non-type template parameter to `func`.
 */
template <Enum E, typename F> inline constexpr auto for_each(F&& func) -> void {
    template for (constexpr auto v : EnumTraits<E>::enum_values_v) { func(v); }
}

/**
 * @brief Iterates over the reflected enumerators of `E` at compile time with their indices.
 *
 * Passes the enumerator reflection and its declaration index as non-type template parameters.
 *
 * @note May be deprecated / deleted in the future as I can't see a great use for this function.
 */
template <Enum E, typename F> inline constexpr auto indexed_for_each(F&& func) -> void {
    template for (constexpr auto i : std::views::indices(EnumTraits<E>::count_v)) {
        func.template operator()<EnumTraits<E>::enums_v[i], i>();
    }
}

/**
 * @brief Returns the declaration index of an enumerator value or name within `E`.
 *
 * Returns `EnumTraits<E>::count_v` if no matching enumerator is found.
 */
template <Enum E, typename Arg = E> [[nodiscard]] constexpr auto index_of(Arg v) noexcept
    -> std::size_t {
    constexpr auto table = [] consteval {
        static_assert(std::same_as<E, Arg> || std::same_as<std::string_view, Arg>);
        if constexpr (std::same_as<E, Arg>) {
            return EnumTraits<E>::enum_values_v;
        } else {
            return EnumTraits<E>::names_v;
        }
    }();
    for (std::size_t i {}; i < EnumTraits<E>::count_v; ++i) {
        if (table[i] == v) {
            return i;
        }
    }
    return EnumTraits<E>::count_v;
}

/**
 * @brief Returns the identifier name of enumerator `v`.
 *
 * The returned `std::string_view` is backed by static storage in `EnumTraits<E>`.
 * Throws `std::out_of_range` if `v` is not a valid enumerator.
 */
template <Enum E> [[nodiscard]] constexpr auto to_string(E v) -> std::string_view {
    return EnumTraits<E>::names_v.at(index_of<E>(v));
}

/**
 * @brief Parses an enumerator of `E` from its identifier name.
 *
 * Throws `std::out_of_range` if `str` does not match any enumerator.
 */
template <Enum E> [[nodiscard]] constexpr auto from_string(std::string_view str) -> E {
    return EnumTraits<E>::enum_values_v.at(index_of<E>(str));
}

/**
 * @brief Returns the enumerator in `E` at declaration index `i`.
 *
 * Throws `std::out_of_range` if `i` is out of bounds.
 */
template <Enum E> [[nodiscard]] constexpr auto from_index(std::size_t i) -> E {
    return EnumTraits<E>::enum_values_v.at(i);
}

/**
 * @brief Returns true if an enumerator in `E` has the underlying integral value `v`.
 */
template <Enum E, typename I>
    requires std::integral<I>
[[nodiscard]] constexpr auto contains(I v) noexcept -> bool {
    static_assert(std::in_range<typename EnumTraits<E>::UnderlyingType>(v),
                  std::format("argument v is out of range of the enum's underlying type: {}",
                              std::meta::identifier_of(std::meta::underlying_type(^^E))));
    constexpr auto table = EnumTraits<E>::integral_values_v;
    return std::ranges::find(table, v) != std::ranges::end(table);
}

/**
 * @brief Dispatches runtime enumerator `v` to the matching `EnumTag` overload in `visitor`.
 */
template <Enum E, typename Visitor> constexpr auto enum_visit(Visitor&& visitor, E v) {
    detail::validate_overloads<E, Visitor>();
    template for (constexpr auto e : EnumTraits<E>::enum_values_v) {
        if (e == v) {
            return visitor.operator()(EnumTag<e> {});
        }
    }
    std::unreachable();
}

} // namespace rsv
