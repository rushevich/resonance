#ifndef RESONANCE_CONCEPTS_HPP
#define RESONANCE_CONCEPTS_HPP
#include <meta>

namespace rsv::resonance {

template <typename E>
concept cEnum = std::is_enum_v<E>;
} // namespace rsv::resonance

#endif
