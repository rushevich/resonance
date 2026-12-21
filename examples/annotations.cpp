#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <format>
#include <iostream>
#include <meta>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>

namespace derive {

struct Debug {};

} // namespace derive

// Returns true if type T carries annotation A.
template <typename T, typename A> [[nodiscard]] consteval auto has_annotation() -> bool {
    return std::ranges::any_of(std::meta::annotations_of(^^T), [](auto ann) {
        return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^A;
    });
}

[[nodiscard]] consteval auto is_string_type(std::meta::info const type) -> bool {
    static constexpr auto string_types
        = std::array { ^^std::string, ^^std::string_view, ^^char const* };
    template for (constexpr auto str_type : string_types) {
        if (std::meta::is_same_type(type, str_type)) {
            return true;
        }
    }
    return false;
}

template <typename T>
concept DebugAnnotated = has_annotation<T, derive::Debug>();

template <typename T>
concept ClassType = std::meta::is_class_type(^^T);

namespace detail {

template <typename OutputIt, ClassType T> [[nodiscard]] auto write(OutputIt out, T const& obj)
    -> OutputIt {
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
            out = write(out, mem_val);
        }
        ++index;
    }
    return std::fill_n(out, 1, " }");
}

} // namespace detail

template <typename T>
    requires DebugAnnotated<T>
struct std::formatter<T> {
    constexpr auto parse(std::format_parse_context& ctx) -> std::format_parse_context::iterator {
        return ctx.begin();
    }

    auto format(T const& value, std::format_context& ctx) const -> std::format_context::iterator {
        return detail::write(ctx.out(), value);
    }
};

struct[[= derive::Debug {}]] A {
    std::string name;
    int x;
    int y;
};

struct[[= derive::Debug {}]] B {
    int x;
    A a;
};

auto main() -> int {
    A const a { .name = "Benn", .x = 10, .y = 5 };
    B const b { .x = 5, .a = a };
    std::cout << std::format("{}\n", a);
    std::cout << std::format("{}\n", b);
    return 0;
}
