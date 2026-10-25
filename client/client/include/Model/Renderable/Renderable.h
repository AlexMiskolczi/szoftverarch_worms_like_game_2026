#pragma once
#include <cstdint>
#include <glm/vec4.hpp>

#include "DTO/GeometryDTO.h"
#include "DTO/TextureDTO.h"

namespace client::model::renderable {

    struct Renderable {
        uint64_t geometryId;
        uint64_t textureId;
    };

    struct RenderableFactoryResult {
        dto::GeometryDTO geometryDTO;
        Renderable renderable;
    };

    class RenderableFactory {
    public:
        RenderableFactory() = default;
        ~RenderableFactory() = default;

        RenderableFactoryResult makeTexturedSquare(uint64_t textureId);
        RenderableFactoryResult makeTexturedTileAnimatedSquare(uint64_t textureId, uint32_t tileCountX, uint32_t tileCountY);
        RenderableFactoryResult makeTexturedSpline(uint64_t textureId, std::vector<glm::vec2> splinePoints, float bottomY);
    private:
        uint64_t _nextGeomId = 0;
    };
}
