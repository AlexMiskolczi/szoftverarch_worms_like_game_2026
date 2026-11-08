#include "Model/Entities/Components/Animation/WeaponAnimationComponent.h"
#include "Model/Entities/Entity.h"
#include "Model/Entities/Components/Data/WeaponStateComponent.h"
#include "Model/Event/EventTypes.h"

namespace client::model::entities::components {
    WeaponAnimationComponent::WeaponAnimationComponent(
        const WeaponAnimationDefinition &animations,
        const event::EventReactor& eventReactor,
        Entity& entity
    ): AnimationComponent(), _entity(entity), _eventSender(eventReactor.sender()) {
        _animations = animations;
        _selectedAnimationType = WeaponAnimationTypes::IDLE;
        _currentAnimationTime = 0.0f;
    }

    void WeaponAnimationComponent::setAnimationState(WeaponAnimationTypes type) {
        _selectedAnimationType = type;
    }

    float WeaponAnimationComponent::getOffsetX() const {
        return _offsetX;
    }

    float WeaponAnimationComponent::getOffsetY() const {
        return _offsetY;
    }

    glm::vec2 WeaponAnimationComponent::getSpriteSize() const {
        auto selectedIt = _animations.find(_selectedAnimationType);
        if (selectedIt != _animations.end()) {
            return {selectedIt->second.tileSize, selectedIt->second.tileSize};
        }
        return {0,0};
    }

    void WeaponAnimationComponent::update(float dt) {
        const auto it = _animations.find(_selectedAnimationType);

        if (it == _animations.end()) {
            return;
        }

        const auto& animation = it->second;

        if (animation.duration <= 0.0f || animation.tileCount == 0) {
            return;
        }

        if (animation.looped) {
            _currentAnimationTime = std::fmod(_currentAnimationTime + dt,animation.duration);
            const float frameDuration = animation.duration / static_cast<float>(animation.tileCount);
            const auto currentTileIndex = std::min(static_cast<uint32_t>(_currentAnimationTime / frameDuration), animation.tileCount - 1);

            _offsetX = animation.offsetX + animation.tileSize * currentTileIndex;
            _offsetY = animation.offsetY;
        }
        else {
            _currentAnimationTime += dt;
            if (_currentAnimationTime > animation.duration) {
                switch (_selectedAnimationType) {
                    case WeaponAnimationTypes::IDLE: {
                        _selectedAnimationType = WeaponAnimationTypes::IDLE;
                        _currentAnimationTime = 0.0f;
                        break;
                    }
                    case WeaponAnimationTypes::FIRE: {
                        if (auto* weaponStatecomponent = _entity.getComponent<WeaponStateComponent>()) {
                            if (weaponStatecomponent->getUseCount() == 0) {
                                _selectedAnimationType = WeaponAnimationTypes::DESTROY;
                                _currentAnimationTime = 0.0f;
                                break;
                            }
                        }
                        _selectedAnimationType = WeaponAnimationTypes::IDLE;
                        _currentAnimationTime = 0.0f;
                        break;
                    }
                    case WeaponAnimationTypes::DESTROY: {
                        _selectedAnimationType = WeaponAnimationTypes::IDLE;
                        _currentAnimationTime = 0.0f;
                        _eventSender.post(events::DestroyEntityEvent{_entity.getId()});
                        break;
                    }
                }
            }
            else {
                const float frameDuration = animation.duration / static_cast<float>(animation.tileCount);
                const auto currentTileIndex = std::min(static_cast<uint32_t>(_currentAnimationTime / frameDuration), animation.tileCount - 1);

                _offsetX = animation.offsetX + animation.tileSize * currentTileIndex;
                _offsetY = animation.offsetY;
            }
        }
    }
}
