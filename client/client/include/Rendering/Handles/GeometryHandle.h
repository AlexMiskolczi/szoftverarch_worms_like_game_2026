#pragma once
#include <cstdint>

namespace client::rendering::handles {
    struct GeometryHandle {
        unsigned int vao = 0;
        unsigned int vertexBuffer = 0;
        unsigned int uvBuffer = 0;
        unsigned int indexBuffer = 0;
        uint32_t vertexCount = 0;
        uint32_t indexCount = 0;
    };
}