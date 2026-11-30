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

/* Overloads for types annotated with `eq` will resolve to this */
template <eq_annotated T> constexpr bool operator==(T const& a, T const& b) {
    template for (constexpr auto mem : nsdm_of(^^T)) {
        const auto& a_mem = a.[:mem:];
        const auto& b_mem = b.[:mem:];
        if (a.[:mem:] != b.[:mem:]) {
            return false;
        }
    }
    return true;
}

template <eq_annotated T> constexpr bool operator!=(T const& a, T const& b) {
    return !(operator== <T>(a, b));
}
}; // namespace rsv
