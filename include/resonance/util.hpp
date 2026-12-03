#pragma once
#include <algorithm>
#include <meta>
#include <ranges>

namespace rsv {

/* Essentially a more logical analog to writing `std::define_static_array` */
consteval auto promote_static_range(auto const& range) { return std::define_static_array(range); }

/*
 * Fetches the non-static data members of `info`
 * `info` should be a reflection of some class / structural type
 */
consteval auto nsdm_of(std::meta::info const info,
                       std::meta::access_context ctx = std::meta::access_context::unchecked()) {
    return promote_static_range(std::meta::nonstatic_data_members_of(info, ctx));
}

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

template <std::meta::info R> consteval auto is_range_type() {
    if (!is_type(R)) {
        return false;
    }
    return std::ranges::range<typename[:R:]>;
}

} // namespace rsv
