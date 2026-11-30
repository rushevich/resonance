#pragma once
#include <random>

namespace rsv {
/* Basic utilities for random number generation. */
inline static auto seeder = std::random_device {};
inline static auto gen = std::mt19937 { seeder() };

inline static auto gen_int(int const min, int const max) {
    return std::uniform_int_distribution<> { min, max }(gen);
};
} // namespace rsv
