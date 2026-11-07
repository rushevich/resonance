#ifndef RESONANCE_FORMAT_HPP
#define RESONANCE_FORMAT_HPP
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
struct debug {
    int indent_width { 2 };
}; // Struct for annotation

namespace detail {
// T has annotation A
template <typename T, typename A> consteval auto has_annotation() {
    return std::ranges::any_of(std::meta::annotations_of(^^T), [](auto ann) {
        return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^A;
    });
}

consteval auto is_string_type(std::meta::info T) {
    static constexpr auto string_types
        = std::array { ^^std::string, ^^std::string_view, ^^char const* };
    template for (constexpr auto sType : string_types) {
        if (std::meta::is_same_type(T, sType)) {
            return true;
        }
    }
    return false;
}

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

/*
  given:
  struct A {
    int x;
    int y
  };

Pretty printing prints as such:

A {
  x: <value>,
  y: <value>
}
*/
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

template <typename T>
    requires rsv::detail::debug_annotated<T>
struct std::formatter<T> {
    constexpr auto parse(std::format_parse_context& ctx) {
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

#endif
