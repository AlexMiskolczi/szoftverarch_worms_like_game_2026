#include "Model/Entities/Systems/Collision/CollisionHandler.h"

#include "Model/Entities/Components/Animation/AnimationComponent.h"
#include "Model/Entities/Components/Animation/ProjectileAnimationComponent.h"
#include "Model/Entities/Components/Physics/PhysicsComponent.h"
#include "Model/Entities/Components/Physics/ProjectilePhysicsComponent.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"

constexpr float EPSILON = 1e-3f;


namespace client::model::systems {
    CollisionHandler::Key CollisionHandler::makeKey(entities::EntityType a, entities::EntityType b) {
        auto [min, max] = std::minmax(a, b);
        return {min, max};
    }

    void CollisionHandler::handleCollision(const entities::systems::CollisionResult &collision) {
        auto typeA = collision.entityA->getType();
        auto typeB = collision.entityB->getType();

        auto key = makeKey(typeA, typeB);

        auto it = _handlers.find(key);
        if (it == _handlers.end())
            return;

        const auto& [first, handler] = it->second;

        if (typeA == first) {
            handler(collision.entityA, collision.entityB, collision.info);
        } else {
            handler(collision.entityB, collision.entityA, collision.info);
        }
    }

    void CollisionHandler::handleProjectileMap(
        entities::Entity *projectile,
        entities::Entity *map,
        const entities::systems::CollisionPointInfo &collision
    ) {
        projectile->removeComponent<entities::components::ProjectilePhysicsComponent>();
        if (auto* animationComponent = projectile->getComponent<entities::components::ProjectileAnimationComponent>())
            animationComponent->setAnimationState(entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::DESTROY);
    }

    void CollisionHandler::handlePlayerProjectile(
        entities::Entity *player,
        entities::Entity *projectile,
        const entities::systems::CollisionPointInfo &collision
    ) {
        projectile->removeComponent<entities::components::ProjectilePhysicsComponent>();
        if (auto* animationComponent = projectile->getComponent<entities::components::ProjectileAnimationComponent>())
            animationComponent->setAnimationState(entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::DESTROY);
    }

    void CollisionHandler::handlePlayerMap(
        entities::Entity *player,
        entities::Entity *map,
        const entities::systems::CollisionPointInfo &collision
    ) {
        if (auto* transformComponent = player->getComponent<entities::components::TransformComponent>()) {
            auto posCorrection = collision.normal * (collision.penetration + EPSILON);
            transformComponent->setPosition(transformComponent->getPosition() + posCorrection);
        }
        if (auto* physicsComponent = player->getComponent<entities::components::PhysicsComponent>()) {
            glm::vec2 velocity = physicsComponent->getVelocity();
            float normalVelocity = glm::dot(velocity, collision.normal);
            if (normalVelocity < 0.0f) {
                velocity -= normalVelocity * collision.normal;
            }
            if (velocity.y > 0.0f) {
                velocity.y = 0.0f;
            }
            physicsComponent->setVelocity(velocity);
            physicsComponent->setGrounded(true);
        }
    }

    void CollisionHandler::handlePlayerBarrier(
        entities::Entity *player,
        entities::Entity *barrier,
        const entities::systems::CollisionPointInfo &collision
    ) {
        if (auto* transformComponent = player->getComponent<entities::components::TransformComponent>()) {
            auto posCorrection = collision.normal * (collision.penetration + EPSILON);
            transformComponent->setPosition(transformComponent->getPosition() + posCorrection);
        }
        if (auto* physicsComponent = player->getComponent<entities::components::PhysicsComponent>()) {
            glm::vec2 velocity = physicsComponent->getVelocity();
            float normalVelocity = glm::dot(velocity, collision.normal);
            if (normalVelocity < 0.0f) {
                velocity -= normalVelocity * collision.normal;
            }
            physicsComponent->setVelocity(velocity);
        }
    }
}
