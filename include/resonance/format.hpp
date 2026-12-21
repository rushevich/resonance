#pragma once

#include "resonance/concepts.hpp"
#include "resonance/util.hpp"

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <format>
#include <meta>
#include <ranges>
#include <type_traits>
#include <utility>

namespace rsv {

/**
 * @brief Reflection annotation enabling automatic `std::formatter` generation for a type.
 *
 * `indent_width` controls indentation for nested types when pretty-printing (`{:#}`).
 */
struct Debug {
    int indent_width { 2 };
};

namespace detail {

template <typename T>
concept DebugAnnotated = has_annotation<T, Debug>();

template <typename OutputIt>
[[nodiscard]] auto indent_left(OutputIt out, int nesting_depth, int indent_size) -> OutputIt {
    return std::fill_n(out, nesting_depth * indent_size, ' ');
}

template <typename T>
    requires DebugAnnotated<T>
[[nodiscard]] consteval auto debug_indent_width() -> int {
    constexpr auto it = std::ranges::find_if(
        std::define_static_array(std::meta::annotations_of(^^T)), [](auto ann) -> auto {
            return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^Debug;
        });
    return std::meta::extract<Debug>(*it).indent_width;
}

template <typename OutputIt, typename T>
    requires DebugAnnotated<T> && ClassType<T>
[[nodiscard]] auto write_basic(OutputIt out, T const& obj) -> OutputIt {
    out = std::format_to(out, "{} ", std::meta::display_string_of(^^T));
    out = std::fill_n(out, 1, "{ ");

    constexpr auto access_ctx = std::meta::access_context::unchecked();
    static constexpr auto nsdm
        = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, access_ctx));
    template for (std::size_t index {}; constexpr auto member : nsdm) {
        constexpr auto mem_type = std::meta::remove_cvref(std::meta::type_of(member));
        constexpr auto mem_id = std::meta::identifier_of(member);
        auto mem_val = obj.[:member:];
        if (index > 0) {
            out = std::fill_n(out, 1, ", ");
        }
        if constexpr (is_string_type(mem_type)) {
            out = std::format_to(out, "{}: \"{}\"", mem_id, mem_val);
        } else if constexpr (std::meta::is_fundamental_type(mem_type)) {
            out = std::format_to(out, "{}: {}", mem_id, mem_val);
        } else if constexpr (std::meta::is_class_type(mem_type)) {
            out = write_basic(out, mem_val);
        }
        ++index;
    }
    return std::fill_n(out, 1, " }");
}

template <typename OutputIt, ClassType T>
[[nodiscard]] auto write_pretty(OutputIt out, T const& obj, int depth = 0) -> OutputIt {
    constexpr auto indent_width = debug_indent_width<T>();
    out = indent_left(out, depth, indent_width);
    out = std::format_to(out, "{} ", std::meta::display_string_of(^^T));
    out = std::fill_n(out, 1, "{\n");

    constexpr auto access_ctx = std::meta::access_context::unchecked();
    static constexpr auto nsdm
        = std::define_static_array(std::meta::nonstatic_data_members_of(^^T, access_ctx));
    template for (std::size_t index {}; constexpr auto member : nsdm) {
        if (index > 0) {
            out = std::fill_n(out, 1, ",\n");
        }
        constexpr auto mem_type = std::meta::remove_cvref(std::meta::type_of(member));
        constexpr auto mem_id = std::meta::identifier_of(member);
        auto mem_val = obj.[:member:];
        if constexpr (is_string_type(mem_type)) {
            out = indent_left(out, depth + 1, indent_width);
            out = std::format_to(out, "{}: \"{}\"", mem_id, mem_val);
        } else if constexpr (std::meta::is_fundamental_type(mem_type)) {
            out = indent_left(out, depth + 1, indent_width);
            out = std::format_to(out, "{}: {}", mem_id, mem_val);
        } else if constexpr (std::meta::is_class_type(mem_type)) {
            out = write_pretty(out, mem_val, depth + 1);
        }
        ++index;
    }
    out = std::fill_n(out, 1, '\n');
    out = indent_left(out, depth, indent_width);
    return std::fill_n(out, 1, "}");
}

} // namespace detail

} // namespace rsv

/**
 * @brief `std::formatter` specialization for types annotated with `rsv::Debug`.
 */
template <typename T>
    requires rsv::detail::DebugAnnotated<T>
struct std::formatter<T> {
public:
    constexpr auto parse(std::format_parse_context& ctx) -> std::format_parse_context::iterator {
        auto const* pos = ctx.begin();
        while (pos != ctx.end() && *pos != '}') {
            if (*pos == '#') {
                pretty_print_ = true;
            }
            ++pos;
        }
        return pos;
    }

    auto format(T const& value, std::format_context& ctx) const -> std::format_context::iterator {
        if (pretty_print_) {
            return rsv::detail::write_pretty(ctx.out(), value);
        }
        return rsv::detail::write_basic(ctx.out(), value);
    }

private:
    bool pretty_print_ { false };
};
