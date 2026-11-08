#pragma once
#include <optional>
#include <variant>
#include <vector>
#include <glm/vec2.hpp>

#include "Model/Entities/Entity.h"

namespace client::model::entities::components {
    class TransformComponent;
}

namespace client::model::entities::systems {

    struct CircleShape {
        float radius=0.5f;
    };

    struct PolylineShape {
        std::vector<glm::vec2> points;
    };

    struct CollisionPointInfo {
        glm::vec2 point;
        glm::vec2 normal;
        float penetration;
    };

    struct CollisionResult {
        Entity* entityA;
        Entity* entityB;
        CollisionPointInfo info;
    };

    using CollisionShape = std::variant<CircleShape, PolylineShape>;

    class CollisionDetector {
    public:
        static std::optional<CollisionResult> detectCollision(
            Entity& entityA,
            Entity& entityB
        );
        static std::optional<CollisionPointInfo> detect(
            const CollisionShape& a,
            const components::TransformComponent& transformA,
            const CollisionShape& b,
            const components::TransformComponent& transformB
        );
    private:
        static std::optional<CollisionPointInfo> handle(
           const CircleShape& a,
           const components::TransformComponent& ta,
           const CircleShape& b,
           const components::TransformComponent& tb
       );

        static std::optional<CollisionPointInfo> handle(
            const CircleShape& circle,
            const components::TransformComponent& tc,
            const PolylineShape& line,
            const components::TransformComponent& tl
        );

        static std::optional<CollisionPointInfo> handle(
            const PolylineShape& line,
            const components::TransformComponent& tl,
            const CircleShape& circle,
            const components::TransformComponent& tc
        );

        static std::optional<CollisionPointInfo> handle(
            const PolylineShape& a,
            const components::TransformComponent& ta,
            const PolylineShape& b,
            const components::TransformComponent& tb
        );
    };
}
