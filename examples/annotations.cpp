#include <algorithm>
#include <concepts>
#include <format>
#include <iostream>
#include <meta>
#include <print>
#include <ranges>
#include <type_traits>

namespace derive {
struct debug {}; // Struct for annotationann::

} // namespace derive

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
concept debug_annotated = has_annotation<T, derive::debug>();

template <typename T>
concept class_type = std::meta::is_class_type(^^T);

namespace detail {

template <typename OutputIt, class_type T> OutputIt write(OutputIt out, T const& obj) {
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
            out = write(out, memVal);
        }
        ++index;
    }
    return out = std::fill_n(out, 1, " }");
}

} // namespace detail

template <typename T>
    requires debug_annotated<T>
struct std::formatter<T> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(T const& t, std::format_context& ctx) const {
        auto out = detail::write(ctx.out(), t);
        return out;
    }
};

struct[[= derive::debug {}]] A {
    std::string name;
    int x;
    int y;
};

struct[[= derive::debug {}]] B {
    int x;
    A a;
};

int main() {
    A a { .name = "Benn", .x = 10, .y = 5 };
    B b { .x = 5, .a = a };
    std::cout << std::format("{}\n", a);
    std::cout << std::format("{}\n", b);
}
