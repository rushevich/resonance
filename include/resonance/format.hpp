#pragma once
#include "concepts.hpp"
#include "util.hpp"

#include <algorithm>
#include <cassert>
#include <concepts>
#include <format>
#include <meta>
#include <ranges>
#include <type_traits>
#include <utility>

namespace rsv {

/*
 * The primary annotation that allows UDTs to be formatted / printed.
 * `indent_width` controls indentation for nested types when pretty-printing.
 * See usage example documentation for how to use `rsv::debug`.
 */
struct debug {
    int indent_width { 2 };
};

/* -------------------------------- */
/* Implementation details below */

namespace detail {
// T has annotation A

template <typename T>
concept debug_annotated = has_annotation<T, debug>();

template <typename OutputIt>
OutputIt indent_left(OutputIt out, int nesting_depth, int indent_size) {
    assert(nesting_depth >= 0 && indent_size >= 0);
    return std::fill_n(out, nesting_depth * indent_size, ' ');
}

template <typename T>
    requires debug_annotated<T>
consteval auto debug_indent_width() {
    constexpr auto it = std::ranges::find_if(
        std::define_static_array(std::meta::annotations_of(^^T)),
        [](auto ann) { return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^debug; });
    return std::meta::extract<debug>(*it).indent_width;
}

template <typename OutputIt, typename T>
    requires debug_annotated<T> && class_type<T>
OutputIt write_basic(OutputIt out, T const& obj) {
    out = std::format_to(out, "{} ", std::meta::display_string_of(^^T));
    out = std::fill_n(out, 1, "{ ");

    constexpr auto aCtx = std::meta::access_context::unchecked();
    static constexpr auto nsdm
        = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, aCtx));
    template for (size_t index {}; constexpr auto member : nsdm) {
        constexpr auto memType = std::meta::remove_cvref(std::meta::type_of(member));
        constexpr auto memId = std::meta::identifier_of(member);
        auto memVal = obj.[:member:];
        if (index > 0) {
            out = std::fill_n(out, 1, ", ");
        }
        if constexpr (is_string_type(memType)) {
            out = std::format_to(out, "{}: \"{}\"", memId, memVal);
        } else if constexpr (std::meta::is_fundamental_type(memType)) {
            out = std::format_to(out, "{}: {}", memId, memVal);
        } else if constexpr (std::meta::is_class_type(memType)) {
            out = write_basic(out, memVal);
        }
        ++index;
    }
    return out = std::fill_n(out, 1, " }");
}

template <typename OutputIt, class_type T>
OutputIt write_pretty(OutputIt out, T const& obj, int depth = 0) {
    constexpr auto indent_width = debug_indent_width<T>();
    out = indent_left(out, depth, indent_width);
    out = std::format_to(out, "{} ", std::meta::display_string_of(^^T));
    out = std::fill_n(out, 1, "{\n");
    constexpr auto aCtx = std::meta::access_context::unchecked();
    static constexpr auto nsdm
        = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, aCtx));
    template for (size_t index {}; constexpr auto member : nsdm) {
        if (index > 0) {
            out = std::fill_n(out, 1, ",\n");
        }
        constexpr auto memType = std::meta::remove_cvref(std::meta::type_of(member));
        constexpr auto memId = std::meta::identifier_of(member);
        auto memVal = obj.[:member:];
        if constexpr (is_string_type(memType)) {
            out = indent_left(out, depth + 1, indent_width);
            out = std::format_to(out, "{}: \"{}\"", memId, memVal);
        } else if constexpr (std::meta::is_fundamental_type(memType)) {
            out = indent_left(out, depth + 1, indent_width);
            out = std::format_to(out, "{}: {}", memId, memVal);
        } else if constexpr (std::meta::is_class_type(memType)) {
            out = write_pretty(out, memVal, depth + 1);
        }
        ++index;
    }
    out = std::fill_n(out, 1, '\n');
    out = indent_left(out, depth, debug_indent_width<T>());
    return out = std::fill_n(out, 1, "}");
}

} // namespace detail

} // namespace rsv

/*
 * Provides overload resolution and selection for types that have the `rsv::debug` annotation.
 * Main mechanism for formatting.
 */
template <typename T>
    requires rsv::detail::debug_annotated<T>
struct std::formatter<T> {
    constexpr auto parse(std::format_parse_context& ctx) {
        /*
         * Parse any formatting flags passed to `std::format`.
         * We can simply use data members as dials and knobs corresponding to the flags.
         */
        auto pos = ctx.begin();
        while (pos != ctx.end() && *pos != '}') {
            if (*pos == '#') {
                prettyPrint_ = true;
            }
            ++pos;
        }
        return pos;
    }

    auto format(T const& t, std::format_context& ctx) const {
        if (prettyPrint_) {
            return rsv::detail::write_pretty(ctx.out(), t);
        }
        return rsv::detail::write_basic(ctx.out(), t);
        std::unreachable();
    }

    bool prettyPrint_ { false };
};
