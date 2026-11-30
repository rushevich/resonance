#pragma once
#include <meta>
#include <type_traits>

namespace rsv {

template <typename E>
concept c_enum = std::is_enum_v<E>;

template <typename T>
concept class_type = std::meta::is_class_type(^^T);

} // namespace rsv
