#pragma once

#include <meta>
#include <type_traits>

namespace rsv {

/**
 * @brief Constrains a type to be an enumeration (scoped or unscoped).
 */
template <typename E>
concept Enum = std::is_enum_v<E>;

/**
 * @brief Constrains a type to be a class or struct type
 */
template <typename T>
concept ClassType = std::meta::is_class_type(^^T);

} // namespace rsv
