#ifndef RESONANCE_CONCEPTS_HPP
#define RESONANCE_CONCEPTS_HPP
#include <meta>

namespace rsv {

template <typename E>
concept cEnum = std::is_enum_v<E>;

template <typename T>
concept class_type = std::meta::is_class_type(^^T);

} // namespace rsv

#endif
