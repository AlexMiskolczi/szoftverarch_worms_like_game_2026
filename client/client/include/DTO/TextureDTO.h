#pragma once
#include <cstdint>
#include <vector>

namespace client::dto {

    enum class TextureFormat: uint8_t {
        RGB = 1,
        RGBA = 2,
        INVALID = 0
    };

    struct TextureDTO {
        uint64_t id;
        uint32_t width;
        uint32_t height;
        TextureFormat format;
        std::vector<std::byte> data;
        bool repeat = false;
    };
}
