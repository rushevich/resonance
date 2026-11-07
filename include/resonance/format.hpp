#include <algorithm>
#include <concepts>
#include <format>
#include <meta>
#include <ranges>
#include <type_traits>

namespace rsv {
namespace ann {
static constexpr std::string_view debug = "DEBUG_ANNOTATION";
} // namespace ann

namespace detail {
// T has annotation A
template <typename T, typename A> consteval auto has_annotation() {
    return std::ranges::any_of(std::meta::annotations_of(^^T), [](auto ann) {
        return std::meta::remove_cvref(std::meta::type_of(ann)) == ^^A;
    });
}

consteval auto is_string_type(std::meta::info T) {
    static constexpr auto string_types
        = std::array { ^^std::string, ^^std::string_view, ^^char const* };
    template for (constexpr auto sType : string_types) {
        if (std::meta::is_same_type(T, sType)) {
            return true;
        }
    }
    return false;
}

template <typename T>
concept debug_annotated = has_annotation<T, ann::debug>();

template <typename T>
concept class_type = std::meta::is_class_type(^^T);

} // namespace detail
} // namespace rsv
