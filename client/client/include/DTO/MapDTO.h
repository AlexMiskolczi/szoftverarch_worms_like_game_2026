#pragma once
#include <string>
#include <vector>
#include <glm/vec2.hpp>

namespace client::dto {
    struct MapDTO {
        int width;
        int height;
        std::vector<glm::vec2> controlPoints;
    };
}
