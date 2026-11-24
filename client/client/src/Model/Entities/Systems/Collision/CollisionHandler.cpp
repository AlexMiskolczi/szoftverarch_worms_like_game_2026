#include "Model/Entities/Systems/Collision/CollisionHandler.h"

#include <iostream>
#include <glm/ext/matrix_projection.hpp>

#include "Model/Entities/Components/Animation/AnimationComponent.h"
#include "Model/Entities/Components/Animation/ProjectileAnimationComponent.h"
#include "Model/Entities/Components/Body/RigidBodyComponent.h"
#include "Model/Entities/Components/Data/DamageDataComponent.h"
#include "Model/Entities/Components/Data/PlayerDataComponent.h"
#include "Model/Entities/Components/Physics/PhysicsComponent.h"
#include "Model/Entities/Components/Physics/ProjectilePhysicsComponent.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"
#include "Model/Event/EventReactor.h"

constexpr float EPSILON = 1e-3f;


namespace client::model::systems {

    CollisionHandler::Key CollisionHandler::makeKey(entities::EntityType a, entities::EntityType b) {
        auto [min, max] = std::minmax(a, b);
        return {min, max};
    }

    void CollisionHandler::handleCollision(const entities::systems::CollisionResult &collision, const event::EventReactor& eventReactor) {
        auto typeA = collision.entityA->getType();
        auto typeB = collision.entityB->getType();

        auto key = makeKey(typeA, typeB);

        auto it = _handlers.find(key);
        if (it == _handlers.end())
            return;

        const auto& [first, handler] = it->second;

        if (typeA == first) {
            handler(collision.entityA, collision.entityB, collision.info, eventReactor);
        } else {
            handler(collision.entityB, collision.entityA, collision.info, eventReactor);
        }
    }

    void CollisionHandler::handleProjectileMap(
        entities::Entity *projectile,
        entities::Entity *map,
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor& eventReactor
    ) {
        projectile->removeComponent<entities::components::ProjectilePhysicsComponent>();
        if (auto* animationComponent = projectile->getComponent<entities::components::ProjectileAnimationComponent>())
            animationComponent->setAnimationState(entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::DESTROY);
    }

    void CollisionHandler::handlePlayerWeapon(
        entities::Entity *player,
        entities::Entity *weapon,
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor& eventReactor
    ) {
        auto sender = eventReactor.sender();
        sender.post(events::WeaponPickupEvent{
            player->getId(),
            weapon->getId(),
        });
    }

    void CollisionHandler::handlePlayerProjectile(
        entities::Entity *player,
        entities::Entity *projectile,
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor& eventReactor
    ) {
        auto* projectileDamageData = projectile->getComponent<entities::components::DamageDataComponent>();
        auto ignoreId = projectileDamageData->getIgnoreEntity();
        if (player->getId() == ignoreId)
            return;

        projectile->removeComponent<entities::components::ProjectilePhysicsComponent>();
        projectile->removeComponent<entities::components::RigidBodyComponent>();
        if (auto* animationComponent = projectile->getComponent<entities::components::ProjectileAnimationComponent>())
            animationComponent->setAnimationState(entities::components::ProjectileAnimationComponent::ProjectileAnimationTypes::DESTROY);


        auto* playerDataComponent = player->getComponent<entities::components::PlayerDataComponent>();
        if (playerDataComponent && projectileDamageData) {
            playerDataComponent->damage(projectileDamageData->getDamage());
        }
    }

    void CollisionHandler::handlePlayerMap(
        entities::Entity *player,
        entities::Entity *map,
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor& eventReactor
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
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor& eventReactor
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


    void CollisionHandler::handlePlayerHitField(
        entities::Entity *player,
        entities::Entity *hitField,
        const entities::systems::CollisionPointInfo &collision,
        const event::EventReactor &eventReactor)
    {
        auto* hitFieldDamageData = hitField->getComponent<entities::components::DamageDataComponent>();
        auto ignoredId = hitFieldDamageData->getIgnoreEntity();
        if (player->getId() == ignoredId)
            return;

        hitField->removeComponent<entities::components::RigidBodyComponent>();
        auto* playerDataComponent = player->getComponent<entities::components::PlayerDataComponent>();
        if (playerDataComponent && hitFieldDamageData) {
            playerDataComponent->damage(hitFieldDamageData->getDamage());
        }
        auto sender = eventReactor.sender();
        sender.post(events::DestroyEntityEvent{.entityId = hitField->getId()});
    }
}
