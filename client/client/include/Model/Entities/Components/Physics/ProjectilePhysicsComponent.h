#pragma once
#include "PhysicsComponent.h"


namespace client::model::entities::components {

    class ProjectilePhysicsComponent : public PhysicsComponent {
    public:
        ProjectilePhysicsComponent(
            TransformComponent& transformComponent,
            const glm::vec2& initialVelocity,
            float gravity = 9.81f
        );
        ~ProjectilePhysicsComponent() override = default;

        void update(float dt) override;

    private:
        glm::vec2 _velocity;
        float _gravity;
    };
}
