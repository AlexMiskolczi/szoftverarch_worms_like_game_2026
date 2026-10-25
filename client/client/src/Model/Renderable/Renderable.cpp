#include "Model/Renderable/Renderable.h"

#include <stdexcept>
#include <glm/geometric.hpp>

namespace client::model::renderable {
    RenderableFactoryResult RenderableFactory::makeTexturedSquare(uint64_t textureId) {
        dto::GeometryDTO dto {
            .id = _nextGeomId++,
            .vertexes = {
                {-0.5f,-0.5f},
                {-0.5f,0.5f},
                {0.5f,0.5f},
                {0.5f,-0.5f}
            },
            .uvs = {
                {0,0},
                {0,1},
                {1,1},
                {1,0}
            },
            .indices ={
                0,1,2,
                2,3,0
            },
        };

        Renderable rend{
            .geometryId = dto.id,
            .textureId = textureId,
        };

        return {
            .geometryDTO = dto,
            .renderable = rend
        };
    }

    RenderableFactoryResult RenderableFactory::makeTexturedTileAnimatedSquare(uint64_t textureId, uint32_t tileCountX, uint32_t tileCountY) {

        auto uvXM = 1.0f / static_cast<float>(tileCountX);
        auto uvYM = 1.0f / static_cast<float>(tileCountY);

        dto::GeometryDTO dto {
            .id = _nextGeomId++,
            .vertexes = {
                    {-0.5f,-0.5f},
                    {-0.5f,0.5f},
                    {0.5f,0.5f},
                    {0.5f,-0.5f}
            },
            .uvs = {
                    {0,0},
                    {0,uvYM},
                    {uvXM, uvYM},
                    {uvXM,0}
            },
            .indices ={
                0,1,2,
                2,3,0
            },
        };

        Renderable rend{
            .geometryId = dto.id,
            .textureId = textureId,
        };

        return {
            .geometryDTO = dto,
            .renderable = rend
        };
    }


    RenderableFactoryResult RenderableFactory::makeTexturedSpline(uint64_t textureId, std::vector<glm::vec2> splinePoints, float bottomY) {

        dto::GeometryDTO geometry{};
        geometry.id = _nextGeomId++;

        const size_t n = splinePoints.size();

        geometry.vertexes.reserve(n * 2);
        geometry.uvs.reserve(n * 2);
        geometry.indices.reserve((n - 1) * 6);

        float accumulatedDistance = 0.0f;

        for (size_t i = 0; i < n; ++i) {
            const auto& point = splinePoints[i];

            if (point.y <= bottomY) {
                throw std::invalid_argument(
                    "Terrain bottom must be below the spline"
                );
            }

            if (i > 0) {
                if (point.x <= splinePoints[i - 1].x) {
                    throw std::invalid_argument(
                        "Spline X coordinates must increase"
                    );
                }

                accumulatedDistance += glm::length(
                    point - splinePoints[i - 1]
                );
            }

            geometry.vertexes.push_back(point);
            geometry.vertexes.emplace_back(point.x,bottomY);

            const float u = glm::clamp(1.0f / accumulatedDistance, 0.0f, 1.0f);
            float bottomV = 1.0f;
            if (point.y == bottomY) {
                bottomV = 0.0f;
            }

            geometry.uvs.emplace_back(u, 0.0f);
            geometry.uvs.emplace_back(u, bottomV);
        }

        for (uint32_t i = 0; i < n - 1; ++i) {
            const uint32_t topLeft = i * 2;
            const uint32_t bottomLeft = topLeft + 1;
            const uint32_t topRight = topLeft + 2;
            const uint32_t bottomRight = topLeft + 3;

            geometry.indices.insert(
                geometry.indices.end(),
                {topLeft, bottomLeft, topRight}
            );

            geometry.indices.insert(
                geometry.indices.end(),
                {topRight, bottomLeft, bottomRight}
            );
        }

        Renderable renderable{
            .geometryId = geometry.id,
            .textureId = textureId
        };

        return {
            .geometryDTO = std::move(geometry),
            .renderable = renderable
        };
    }
}
