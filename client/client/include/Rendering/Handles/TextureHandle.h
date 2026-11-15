#pragma once
#include <cstdint>

namespace client::rendering::handles {
    struct TextureHandle {
        unsigned int handle = 0;
        uint32_t width = 0;
        uint32_t height = 0;
    };
}
