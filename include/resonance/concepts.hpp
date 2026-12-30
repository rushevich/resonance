#pragma once

#include "util.hpp"

#include <meta>
#include <type_traits>
#include <utility>

namespace rsv {

/**
 * @brief Constrains a type to be an enumeration (scoped or unscoped).
 */
template <typename E>
concept Enum = std::is_enum_v<E>;

/**
 * @brief Constrains a type to be a class or struct type (UDT).
 */
template <typename T>
concept ClassType = std::meta::is_class_type(^^T);

/**
 * @brief Constrains a type to be a type that is serializable.
 *
 * @note Realistically, many more types should be semantically serializable, but this can be
 * expanded on later. Constraining to structural is a wise first "upper bound."
 */
template <typename T>
concept Serializable = std::meta::is_structural_type(^^T);

} // namespace rsv
