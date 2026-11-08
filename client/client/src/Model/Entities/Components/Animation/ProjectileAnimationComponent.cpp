#include "Model/Entities/Components/Animation/ProjectileAnimationComponent.h"
#include "Model/Entities/Entity.h"
#include "Model/Event/EventTypes.h"

namespace client::model::entities::components {
    ProjectileAnimationComponent::ProjectileAnimationComponent(
        const ProjectileAnimationDefinition &animations,
        const event::EventReactor &eventReactor,
        Entity &entity
    ) : AnimationComponent(), _entity(entity), _eventSender(eventReactor.sender()) {
        _animations = animations;
        _selectedAnimationType = ProjectileAnimationTypes::IDLE;
        _currentAnimationTime = 0.0f;
    }

    void ProjectileAnimationComponent::setAnimationState(ProjectileAnimationTypes type) {
        _selectedAnimationType = type;
    }

    float ProjectileAnimationComponent::getOffsetX() const {
        return _offsetX;
    }

    float ProjectileAnimationComponent::getOffsetY() const {
        return _offsetY;
    }

    glm::vec2 ProjectileAnimationComponent::getSpriteSize() const {
        auto selectedIt = _animations.find(_selectedAnimationType);
        if (selectedIt != _animations.end()) {
            return {selectedIt->second.tileSize, selectedIt->second.tileSize};
        }
        return {0,0};
    }

    void ProjectileAnimationComponent::update(float dt) {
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
                    case ProjectileAnimationTypes::IDLE: {
                        _selectedAnimationType = ProjectileAnimationTypes::IDLE;
                        _currentAnimationTime = 0.0f;
                        break;
                    }
                    case ProjectileAnimationTypes::DESTROY: {
                        _selectedAnimationType = ProjectileAnimationTypes::IDLE;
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
