#pragma once

#include <concepts>
#include <random>

namespace rsv {
namespace detail {

inline auto seeder = std::random_device {};
inline auto gen = std::mt19937 { seeder() };

} // namespace detail

/**
 * @brief Generates a uniformly distributed random integer in the closed range [min, max].
 */
template <typename T>
    requires std::integral<T>
[[nodiscard]] inline auto gen_num(T const min, T const max) -> T {
    return std::uniform_int_distribution<T> { min, max }(detail::gen);
}

/**
 * @brief Generates a uniformly distributed random floating-point value in [min, max).
 */
template <typename T>
    requires std::floating_point<T>
[[nodiscard]] inline auto gen_num(T const min, T const max) -> T {
    return std::uniform_real_distribution<T> { min, max }(detail::gen);
}

} // namespace rsv
