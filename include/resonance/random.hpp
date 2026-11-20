#pragma once
#include <random>

namespace rsv {
inline static auto seeder = std::random_device {};
inline static auto gen = std::mt19937 { seeder() };

inline static auto gen_int(int min, int max) {
    return std::uniform_int_distribution<> { min, max }(gen);
};
} // namespace rsv
