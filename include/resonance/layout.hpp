#pragma once

#include <algorithm>
#include <functional>
#include <meta>
#include <ranges>

namespace rsv {

/**
 * @brief Compile-time layout diagnostic helper; instantiating with `false` emits a deprecation
 * warning when a type's members are not ordered by descending size.
 */
template <bool Ok> struct LayoutCheck {
    static constexpr bool value = true;
};

template <> struct LayoutCheck<false> {
    [[deprecated("members not sorted by size, poor layout / padding likely")]]
    static constexpr bool value
        = false;
};

template <bool Ok> inline constexpr bool layout_check_v = LayoutCheck<Ok>::value;

} // namespace rsv

#define RESONANCE_ANALYZE(type_name)                                                               \
    consteval {                                                                                    \
        static constexpr auto nsdm                                                                 \
            = std::define_static_array(std::meta::nonstatic_data_members_of(                       \
                ^^type_name, std::meta::access_context::unchecked()));                             \
        constexpr bool ok                                                                          \
            = std::ranges::is_sorted(nsdm, std::ranges::greater {},                                \
                                     [](std::meta::info m) { return std::meta::size_of(m); });     \
        static_cast<void>(rsv::LayoutCheck<ok>::value);                                            \
    }
