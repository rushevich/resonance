#pragma once
#include "resonance/concepts.hpp"

#include <cstdint>
#include <cstring>
#include <meta>

namespace rsv {

/**
 * @brief Enumeration for selecting which serializers to generate.
 */
enum class SerializeOptions : std::uint8_t {
    binary = 1U << 0,
    json = 1U << 1,
};

constexpr auto operator|(SerializeOptions a, SerializeOptions b) -> SerializeOptions {
    return static_cast<SerializeOptions>(static_cast<std::uint8_t>(a)
                                         | static_cast<std::uint8_t>(b));
}

constexpr auto operator&(SerializeOptions a, SerializeOptions b) -> SerializeOptions {
    return static_cast<SerializeOptions>(static_cast<std::uint8_t>(a)
                                         & static_cast<std::uint8_t>(b));
}

/**
 * @brief When used as an annotation, opts the type into being serialized as binary, granted the
 * type is serializable (see `Serializable` concept).
 */
inline constexpr SerializeOptions ser_bin = SerializeOptions::binary;

/**
 * @brief When used as an annotation, opts the type into being serialized as json, granted the type
 * is serializable (see `Serializable` concept).
 */
inline constexpr SerializeOptions ser_json = SerializeOptions::json;

/**
 * @brief Outputs a std::array of std::byte with the packed data from `inp`.
 */
template <Serializable T> constexpr auto serialize_bin(T const& inp) {
    consteval {
        constexpr auto ann
            = promote_static_range(std::meta::annotations_of_with_type(^^T, ^^SerializeOptions));
        static_assert(ann.size() == 1, "Type T must have exactly one SerializeOptions annotation.");
        static_assert(std::meta::extract<SerializeOptions>(ann[0]) & ser_bin,
                      "The Serialize annotating type T does not have the binary option set.");
    }
    std::array<std::byte, size_of_raw(inp)> out {};
    std::size_t cur {};
    template for (constexpr auto dm : nsdm_of(^^T)) {
        auto const& val = inp.[:dm:];
        std::memcpy(out.data() + cur, &val, sizeof(val));
        cur += sizeof(val);
    }
    return out;
}

} // namespace rsv
