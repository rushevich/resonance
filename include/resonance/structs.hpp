#pragma once
#include "util.hpp"

#include <meta>

namespace rsv {

/*
 * `eq` is to be used as an annotation for structs to have automatically generated equality
 * operators
 */
struct eq {};

template <typename T>
concept eq_annotated = has_annotation<T, eq>();

/* Implementation details */
namespace detail {
template <std::ranges::range R> constexpr bool eq_impl(const R& a, const R& b) {
    auto a_it = begin(a);
    auto b_it = begin(b);
    for (; a_it != end(a) && b_it != end(b); ++a_it, ++b_it) {
        if (*a_it != *b_it) {
            return false;
        }
    }
    /* Different lengths */
    if (a_it != end(a) || b_it != end(b)) {
        return false;
    }
    return true;
}

template <eq_annotated T> constexpr bool eq_impl(const T& a, const T& b) { return a == b; }
} // namespace detail

/* Overloads for types annotated with `eq` will resolve to this */
template <eq_annotated T> constexpr bool operator==(T const& a, T const& b) {
    template for (constexpr auto mem : nsdm_of(^^T)) {
        const auto& a_mem = a.[:mem:];
        const auto& b_mem = b.[:mem:];
        if (!detail::eq_impl(a_mem, b_mem)) {
            return false;
        }
    }
    return true;
}

template <eq_annotated T> constexpr bool operator!=(T const& a, T const& b) {
    return !(operator== <T>(a, b));
}
}; // namespace rsv
