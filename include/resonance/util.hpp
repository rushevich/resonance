#ifndef RESONANCE_UTIL_HPP
#define RESONANCE_UTIL_HPP
#include <meta>

namespace rsv {
consteval auto promote_static_range(auto const& range) {
    return std::define_static_array(range);
}

consteval auto nsdm_of(std::meta::info info,
                       std::meta::access_context ctx = std::meta::access_context::unchecked()) {
    return promote_static_range(std::meta::nonstatic_data_members_of(info, ctx));
}
} // namespace rsv

#endif
