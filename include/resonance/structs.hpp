#pragma once

#include "resonance/util.hpp"

#include <meta>
#include <ranges>

namespace rsv {

/**
 * @brief Reflection annotation enabling automatic equality operators for a struct.
 */
struct Eq {};

/**
 * @brief Constrains a type to carry the `rsv::Eq` reflection annotation.
 */
template <typename T>
concept EqAnnotated = has_annotation<T, Eq>();

namespace detail {

template <typename T> [[nodiscard]] constexpr auto eq_impl(T const& a, T const& b) -> bool {
    if constexpr (EqAnnotated<T>) {
        template for (constexpr auto mem : nsdm_of(^^T)) {
            if (!eq_impl(a.[:mem:], b.[:mem:])) {
                return false;
            }
        }
        return true;
    } else if constexpr (std::ranges::range<T const>) {
        auto a_it = std::ranges::begin(a);
        auto b_it = std::ranges::begin(b);
        auto a_end = std::ranges::end(a);
        auto b_end = std::ranges::end(b);
        for (; a_it != a_end && b_it != b_end; ++a_it, ++b_it) {
            if (!eq_impl(*a_it, *b_it)) {
                return false;
            }
        }
        // Different lengths
        return a_it == a_end && b_it == b_end;
    } else {
        return a == b;
    }
}

} // namespace detail

/**
 * @brief Generated equality operator for types annotated with `rsv::Eq`.
 */
template <EqAnnotated T> [[nodiscard]] constexpr auto operator==(T const& a, T const& b) -> bool {
    return detail::eq_impl(a, b);
}

/**
 * @brief Generated inequality operator for types annotated with `rsv::Eq`.
 */
template <EqAnnotated T> [[nodiscard]] constexpr auto operator!=(T const& a, T const& b) -> bool {
    return !detail::eq_impl(a, b);
}

} // namespace rsv
