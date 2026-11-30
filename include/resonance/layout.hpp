#pragma once
#include <algorithm>
#include <meta>
#include <ranges>

/*
 * struct template that, when instantiated with `false` emits a warning.
 * Should only be instantiated with `false` if there is indeed a poorly laid out struct.
 */
template <bool Ok> struct layout_check {
    static constexpr bool value = true;
};

template <> struct layout_check<false> {
    [[deprecated(
        "members not sorted by size, poor layout / padding likely")]] static constexpr bool value
        = false;
};

template <bool Ok> inline constexpr bool layout_check_v = layout_check<Ok>::value;

#define ANALYZE(type_name)                                                                   \
    consteval {                                                                              \
        static constexpr auto nsdm = define_static_array(                                    \
            nonstatic_data_members_of(^^type_name, std::meta::access_context::unchecked())); \
        constexpr bool ok                                                                    \
            = std::ranges::is_sorted(nsdm, std::ranges::greater {}, [](std::meta::info m) {  \
                  return std::meta::size_of(m);                                              \
              });                                                                            \
        (void)layout_check<ok>::value;                                                       \
    }
