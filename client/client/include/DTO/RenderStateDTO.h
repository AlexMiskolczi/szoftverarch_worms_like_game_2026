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
        glm::vec2 animSpriteSize;
        uint32_t facingRight;
    };

    struct RenderStateDTO {
        StaticRenderInstanceDTO background;
        StaticRenderInstanceDTO map;
        std::vector<StaticRenderInstanceDTO> entities;
        std::vector<AnimatedRenderInstanceDTO> animated;
        glm::mat4 projection;
        glm::mat4 view;

        float playerHealth;
        float playerMaxHealth;
        float opponentHealth;
        float opponentMaxHealth;
        float remainingSecond;
        bool finished;
        bool won;
    };

    using RenderState = std::atomic<std::shared_ptr<const RenderStateDTO>>;

}
