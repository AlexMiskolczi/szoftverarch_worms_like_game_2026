#include "Model/Entities/Systems/Collision/CollisionDetector.h"

#include <algorithm>
#include <iostream>
#include <ostream>

#include "Model/Entities/Components/Body/RigidBodyComponent.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"

constexpr float EPSILON = 1e-6f;


namespace client::model::entities::systems {
    std::optional<CollisionResult> CollisionDetector::detectCollision(
        Entity &entityA,
        Entity &entityB
    ) {
        auto rigidBodyA = entityA.getComponent<components::RigidBodyComponent>();
        auto rigidBodyB = entityB.getComponent<components::RigidBodyComponent>();
        auto transformA = entityA.getComponent<components::TransformComponent>();
        auto transformB = entityB.getComponent<components::TransformComponent>();

        if (rigidBodyA && rigidBodyB && transformA && transformB) {
            auto result = rigidBodyA->collide(*transformA, *transformB, *rigidBodyB);
            if (result != std::nullopt) {
                return CollisionResult {
                    .entityA = &entityA,
                    .entityB = &entityB,
                    .info = *result
                };
            }
        }
        return std::nullopt;
    }


    std::optional<CollisionPointInfo> CollisionDetector::detect(
        const CollisionShape &a,
        const components::TransformComponent &transformA,
        const CollisionShape &b,
        const components::TransformComponent &transformB
    ) {

        auto result = std::visit([&](const auto& shapeA, const auto& shapeB) {
                return handle(shapeA, transformA, shapeB, transformB);
            },a,b
        );

        return result;
    }

    static float worldRadius(const CircleShape& circle, const components::TransformComponent& t) {
        auto scale = t.getScale();
        return std::abs(circle.radius) * std::max(std::abs(scale.x), std::abs(scale.y));
    }

    glm::vec2 safeNormalize(const glm::vec2& v, const glm::vec2& fallback = {1.0f, 0.0f}) {
        const float len2 = glm::dot(v, v);

        if (len2 <= EPSILON * EPSILON) {
            return fallback;
        }

        return v / std::sqrt(len2);
    }


    std::optional<CollisionPointInfo> CollisionDetector::handle(
        const CircleShape &a,
        const components::TransformComponent &ta,
        const CircleShape &b,
        const components::TransformComponent &tb
    ) {
        const float radiusA = worldRadius(a, ta);
        const float radiusB = worldRadius(b, tb);

        const glm::vec2 delta = ta.getPosition() - tb.getPosition();

        const float distance2 = glm::dot(delta, delta);
        const float radiusSum = radiusA + radiusB;

        if (distance2 > radiusSum * radiusSum) {
            return std::nullopt;
        }

        const float distance = std::sqrt(distance2);

        const glm::vec2 normal = safeNormalize(delta);

        const float penetration = std::max(
            0.0f,
            radiusSum - distance
        );

        const glm::vec2 pointA = ta.getPosition() + normal * radiusA;
        const glm::vec2 pointB = tb.getPosition() - normal * radiusB;

        return CollisionPointInfo{
            .point = (pointA + pointB) * 0.5f,
            .normal = normal,
            .penetration = penetration
        };
    }


    glm::vec2 transformPoint(const glm::vec2& point, const components::TransformComponent& transform) {
        return glm::vec2{transform.getTransform() * glm::vec4{point, 0.0f, 1.0f}};
    }

    std::optional<CollisionPointInfo> CollisionDetector::handle(
        const CircleShape& circle,
        const components::TransformComponent& tc,
        const PolylineShape& line,
        const components::TransformComponent& tl
    ) {
        if (line.points.size() < 2)
            return std::nullopt;

        const glm::vec2 center = tc.getPosition();
        const float radius = worldRadius(circle, tc);

        float bestPenetration = 0.0f;
        glm::vec2 bestPoint{};
        glm::vec2 bestNormal{};

        for (size_t i = 0; i + 1 < line.points.size(); ++i) {
            const glm::vec2 p1 = transformPoint(line.points[i], tl);
            const glm::vec2 p2 = transformPoint(line.points[i + 1], tl);

            const glm::vec2 d = p2 - p1;
            const float length2 = glm::dot(d, d);

            if (length2 <= EPSILON * EPSILON)
                continue;

            const float t = std::clamp(
                glm::dot(center - p1, d) / length2,
                0.0f,
                1.0f
            );

            const glm::vec2 closest = p1 + t * d;
            const glm::vec2 diff = center - closest;

            const float distance2 = glm::dot(diff, diff);

            if (distance2 > radius * radius)
                continue;

            glm::vec2 normal = glm::normalize(
                glm::vec2{-d.y, d.x}
            );

            if (normal.y < 0.0f)
                normal = -normal;

            const float signedDistance = glm::dot(diff, normal);
            const float penetration = radius - signedDistance;

            if (penetration > bestPenetration) {
                bestPenetration = penetration;
                bestPoint = closest;
                bestNormal = normal;
            }
        }

        if (bestPenetration <= 0.0f)
            return std::nullopt;
        
        return CollisionPointInfo{
            .point = bestPoint,
            .normal = bestNormal,
            .penetration = bestPenetration
        };
    }

    std::optional<CollisionPointInfo> CollisionDetector::handle(
        const PolylineShape &line,
        const components::TransformComponent &tl,
        const CircleShape &circle,
        const components::TransformComponent &tc
    ) {
        return handle(circle, tc, line, tl);
    }


    std::optional<CollisionPointInfo> CollisionDetector::handle(
        const PolylineShape &a,
        const components::TransformComponent &ta,
        const PolylineShape &b,
        const components::TransformComponent &tb
    ) {
        return std::nullopt;
    }
}
