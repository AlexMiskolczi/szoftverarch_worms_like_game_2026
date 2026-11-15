#include "Model/Entities/Components/Input/WeaponInputHandlerComponent.h"

#include "Model/Entities/Components/Animation/WeaponAnimationComponent.h"
#include "Model/Entities/Components/Data/WeaponStateComponent.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"


namespace client::model::entities::components {
    void WeaponInputHandlerComponent::handleMouseEvent(const events::MouseEvent &mouseEvent) {
        if (mouseEvent.fromOpponent != _opponent)
            return;

        if (mouseEvent.button == events::MouseButton::MOUSE_LEFT) {
            if (!_entity.hasOwner())
                return;

            auto& parentEntity = _entity.getOwner();

            auto* transformComponent = parentEntity.getComponent<TransformComponent>();
            if (!transformComponent)
                return;

            auto* animationComponent = _entity.getComponent<WeaponAnimationComponent>();
            if (!animationComponent)
                return;

            auto* weaponData = _entity.getComponent<WeaponStateComponent>();
            if (!weaponData)
                return;

            auto positon = transformComponent->getPosition();


            if (weaponData->canShot()) {
                if (weaponData->isMelee()) {
                    events::SpawnHitFieldEvent spawnHitField {
                        .startPosition = positon,
                        .radius = 2.0f,
                        .ignoreEntity = parentEntity.getId(),
                        .damage = weaponData->getDamage()
                    };

                    _eventSender.post(spawnHitField);
                    animationComponent->setAnimationState(WeaponAnimationComponent::WeaponAnimationTypes::FIRE);
                }
                else {
                    glm::vec2 direction = (mouseEvent.point - positon);
                    direction = glm::normalize(direction);

                    events::SpawnProjectileEvent spawnProjectile {
                        .startPosition = positon + 1.5f * direction,
                        .direction = direction,
                        .velocity = weaponData->getProjectileSpeed(),
                        .ignoreEntity = parentEntity.getId(),
                        .damage = weaponData->getDamage(),
                        .texture = weaponData->getProjectileTexture()
                    };

                    _eventSender.post(spawnProjectile);
                    animationComponent->setAnimationState(WeaponAnimationComponent::WeaponAnimationTypes::FIRE);
                }

                weaponData->signalShot();
            }
        }
    }
}
