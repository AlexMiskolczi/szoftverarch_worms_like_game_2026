#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace client::dto {

    struct StaticRenderInstanceDTO {
        uint64_t geometryId;
        uint64_t textureId;
        glm::mat4 transform = glm::identity<glm::mat4>();
    };

    struct AnimatedRenderInstanceDTO {
        uint64_t geometryId;
        uint64_t textureId;
        glm::mat4 transform = glm::identity<glm::mat4>();
        float animOffsetX = 0.0f;
        float animOffsetY = 0.0f;
    };

    struct RenderStateDTO {
        StaticRenderInstanceDTO background;
        StaticRenderInstanceDTO map;
        std::vector<AnimatedRenderInstanceDTO> animated;
        float worldSizeX = 0.0f;
        float worldSizeY = 0.0f;
    };

    using RenderState = std::atomic<std::shared_ptr<const RenderStateDTO>>;

}
