#pragma once
#include "PhysicsComponent.h"

namespace client::model::entities::components {
    static constexpr float MIN_FALL_TIME = 0.15f;
    static constexpr float MIN_FALL_DISTANCE = 0.4f;

    class PlayerPhysicsComponent : public PhysicsComponent {
    public:

        enum class JumpState {
            NONE=0,
            RISING=1,
            FALLING=2,
        };

        PlayerPhysicsComponent(
            MovementComponent& movementComponent,
            TransformComponent& transformComponent,
            float moveSpeed,
            float jumpSpeed,
            float gravity = 9.81f
        );
        ~PlayerPhysicsComponent() override = default;

        void update(float dt) override;
        void updateAirState(float dt);

        JumpState getJumpState();

    private:
        float _airborneTime = 0.0f;
        float _lastGroundedY = 0.0f;
        float _moveSpeed;
        float _jumpSpeed;
        float _gravity;
        JumpState _jumpState = JumpState::NONE;
        MovementComponent& _movementComponent;
    };
}
