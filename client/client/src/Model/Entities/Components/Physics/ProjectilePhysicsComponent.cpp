#include "Model/Entities/Components/Physics/ProjectilePhysicsComponent.h"

namespace client::model::entities::components {
    ProjectilePhysicsComponent::ProjectilePhysicsComponent(
        TransformComponent &transformComponent,
        const glm::vec2 &initialVelocity,
        float gravity
    ): PhysicsComponent(transformComponent) {
        _gravity = gravity;
        _velocity = initialVelocity;
    }


    void ProjectilePhysicsComponent::update(float dt) {
        _velocity.y -= _gravity * dt;
        auto position = _transformComponent.getPosition();
        position += _velocity * dt;
        _transformComponent.setPosition(position);
    }
}
