#include "Model/Entities/Components/Physics/PlayerPhysicsComponent.h"

#include <iostream>


namespace client::model::entities::components {
    PlayerPhysicsComponent::PlayerPhysicsComponent(
        MovementComponent &movementComponent,
        TransformComponent &transformComponent,
        float moveSpeed, float jumpSpeed, float gravity
    ) : PhysicsComponent(transformComponent),
    _moveSpeed(moveSpeed), _jumpSpeed(jumpSpeed), _gravity(gravity), _movementComponent(movementComponent) {}

    void PlayerPhysicsComponent::update(float dt) {
        auto direction = _movementComponent.getDirection();
        if (glm::length(direction) != 0.0f) {
            direction = glm::normalize(direction);
        }

        _velocity.x = direction.x * _moveSpeed;

        if (direction.y > 0.0f && _grounded) {
            _velocity.y += direction.y * _jumpSpeed;
            _grounded = false;
            _jumpState = JumpState::RISING;
            _airborneTime = 0.0f;
        }

        if (direction.y < 0.0f && !_grounded) {
            _velocity.y += direction.y * _jumpSpeed;
        }

        if (!_grounded || _velocity.x != 0.0f) {
            _velocity.y -= _gravity * dt;
            _grounded = false;
        }

        auto position = _transformComponent.getPosition();
        position += _velocity * dt;

        _transformComponent.setPosition(position);
    }


    void PlayerPhysicsComponent::updateAirState(float dt) {
        const auto position = _transformComponent.getPosition();

        if (_grounded) {
            _jumpState = JumpState::NONE;
            _airborneTime = 0.0f;
            _lastGroundedY = position.y;
            return;
        }

        _airborneTime += dt;

        if (_jumpState == JumpState::RISING) {
            if (_velocity.y <= 0.0f) {
                _jumpState = JumpState::FALLING;
            }
            return;
        }

        if (_jumpState == JumpState::NONE) {
            const float fallDistance = _lastGroundedY - position.y;

            if (_velocity.y < 0.0f &&
                _airborneTime >= MIN_FALL_TIME &&
                fallDistance >= MIN_FALL_DISTANCE) {

                _jumpState = JumpState::FALLING;
            }
        }
    }

    PlayerPhysicsComponent::JumpState PlayerPhysicsComponent::getJumpState() {
        return _jumpState;
    }
}
