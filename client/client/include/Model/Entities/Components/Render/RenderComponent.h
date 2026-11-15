#pragma once
#include <cstdint>
#include <glm/vec4.hpp>
#include "Model/Entities/Components/Component.h"
#include "DTO/GeometryDTO.h"
#include "DTO/TextureDTO.h"

namespace client::model::entities::components {

    class RenderComponent: public Component {
    public:
        RenderComponent(uint64_t geometryId, uint64_t textureId);
        ~RenderComponent() override;

        [[nodiscard]] uint64_t getGeometryId() const;
        [[nodiscard]] uint64_t getTextureId() const;

    private:
        uint64_t _geometryId;
        uint64_t _textureId;
    };

    class RenderableComponentFactory {
    public:
        RenderableComponentFactory() = default;
        ~RenderableComponentFactory() = default;

        dto::GeometryDTO makeTexturedSquare();
        dto::GeometryDTO makeTexturedTileAnimatedSquare();
        dto::GeometryDTO makeTexturedSpline(std::vector<glm::vec2> splinePoints, float bottomY);
    private:
        uint64_t _nextGeomId = 0;
    };
}
