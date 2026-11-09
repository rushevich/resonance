#ifndef RESONANCE_RANDOM_HPP
#define RESONANCE_RANDOM_HPP
#include <random>

namespace rsv {
inline static auto seeder = std::random_device {};
inline static auto gen = std::mt19937 { seeder() };

inline static auto gen_int(int min, int max) {
    return std::uniform_int_distribution<> { min, max }(gen);
};
} // namespace rsv

#endif
