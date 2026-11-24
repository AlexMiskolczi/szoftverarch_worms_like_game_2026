#include "Model/Entities/Components/Animation/PlayerAnimationComponent.h"
#include "Model/Entities/Components/Physics/PhysicsComponent.h"
#include "Model/Entities/Entity.h"
#include "Model/Entities/Components/Physics/PlayerPhysicsComponent.h"


namespace client::model::entities::components {
    PlayerAnimationComponent::PlayerAnimationComponent(const PlayerAnimationDefinition &animations) : AnimationComponent() {
        _animations = animations;
        _selectedAnimationType = PlayerAnimationTypes::IDLE;
        _currentAnimationTime = 0.0f;
    }


    void PlayerAnimationComponent::update(float dt) {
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
        }
        else {
            _currentAnimationTime += dt;
        }
        const float frameDuration = animation.duration / static_cast<float>(animation.tileCount);
        const auto currentTileIndex = std::min(static_cast<uint32_t>(_currentAnimationTime / frameDuration), animation.tileCount - 1);

        _offsetX = animation.offsetX + animation.tileSize * currentTileIndex;
        _offsetY = animation.offsetY;
    }


    void PlayerAnimationComponent::setAnimationState(Entity& entity) {
        auto newState = PlayerAnimationTypes::IDLE;

        auto physicsComponent = entity.getComponent<PlayerPhysicsComponent>();
        auto movementComponent = entity.getComponent<MovementComponent>();

        if (physicsComponent && movementComponent) {
            const auto direction = movementComponent->getDirection();
            const auto velocity = physicsComponent->getVelocity();

            switch (physicsComponent->getJumpState()) {
                case PlayerPhysicsComponent::JumpState::RISING:
                    newState = PlayerAnimationTypes::JUMP;
                    break;

                case PlayerPhysicsComponent::JumpState::FALLING:
                    newState = PlayerAnimationTypes::FALL;
                    break;

                case PlayerPhysicsComponent::JumpState::NONE:
                    if (direction.x != 0.0f) {
                        newState = PlayerAnimationTypes::WALK;
                    }
                    break;
            }

            if (velocity.x > 1e-2f) {
                _facingRight = false;
            }
            else if (velocity.x < -1e-2f) {
                _facingRight = true;
            }
        }

        if (newState != _selectedAnimationType) {
            _selectedAnimationType = newState;
            _currentAnimationTime = 0.0f;
        }
    }


    float PlayerAnimationComponent::getOffsetX() const {
        return _offsetX;
    }

    float PlayerAnimationComponent::getOffsetY() const {
        return _offsetY;
    }

    glm::vec2 PlayerAnimationComponent::getSpriteSize() const {
        auto selectedIt = _animations.find(_selectedAnimationType);
        if (selectedIt != _animations.end()) {
            return {selectedIt->second.tileSize, selectedIt->second.tileSize};
        }
        return {0,0};
    }

    uint8_t PlayerAnimationComponent::getAnimationType() const {
        return static_cast<uint8_t>(_selectedAnimationType);
    }

    float PlayerAnimationComponent::getAnimationTime() const {
        return _currentAnimationTime;
    }

    void PlayerAnimationComponent::setAnimationTime(float time){
        _currentAnimationTime = time;
    }

    void PlayerAnimationComponent::setAnimationType(uint8_t type) {
        _selectedAnimationType = static_cast<PlayerAnimationTypes>(type);
    }
}
