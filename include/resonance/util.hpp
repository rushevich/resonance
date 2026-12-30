#pragma once

#include <algorithm>
#include <array>
#include <meta>
#include <ranges>
#include <string>
#include <string_view>

namespace rsv {

/**
 * @brief Promotes a compile-time range to a static array backed by static storage.
 */
[[nodiscard]] consteval auto promote_static_range(auto const& range) {
    return std::define_static_array(range);
}

/**
 * @brief Returns a static array of reflected non-static data members for the given type info.
 * @param info Reflection of a class or structural type.
 * @param ctx Access context controlling member visibility.
 */
[[nodiscard]] consteval auto nsdm_of(std::meta::info const info,
                                     std::meta::access_context ctx
                                     = std::meta::access_context::unchecked()) {
    return promote_static_range(std::meta::nonstatic_data_members_of(info, ctx));
}

/**
 * @brief Returns true if type `T` carries C++26 reflection annotation `A`.
 */
template <typename T, typename A> [[nodiscard]] consteval auto has_annotation() -> bool {
    return std::ranges::any_of(std::meta::annotations_of(^^T), [](auto ann) {
        return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^A;
    });
}

/**
 * @brief Returns true if reflected `type` is a standard string type (`std::string`,
 * `std::string_view`, or `char const*`).
 */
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

/**
 * @brief Returns true if reflected `R` is a type satisfying `std::ranges::range`.
 */
template <std::meta::info R> [[nodiscard]] consteval auto is_range_type() -> bool {
    if (!std::meta::is_type(R)) {
        return false;
    }
    return std::ranges::range<typename[:R:]>;
}

/**
 * @brief Calculates the size of the passed in object ignoring padding between the immediate data
 * members (no descent into contained members).
 */
template <typename T> [[nodiscard]] consteval auto size_of_raw(T const&) -> std::size_t {
    std::size_t res {};
    template for (constexpr auto dm : nsdm_of(^^T)) { res += std::meta::size_of(dm); }
    return res;
}

} // namespace rsv
