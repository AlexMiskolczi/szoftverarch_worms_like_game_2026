#pragma once
#include "Model/Entities/Components/Component.h"
#include "Model/Entities/Components/Movement/MovementComponent.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"


namespace client::model::entities::components {
    class PhysicsComponent: public Component {
    public:
        PhysicsComponent(TransformComponent& transformComponent)
        : _transformComponent(transformComponent) {};
        ~PhysicsComponent() override = default;

        virtual void update(float dt) = 0;

        void setGrounded(bool grounded) {
            _grounded = grounded;
        };

        void setVelocity(glm::vec2 velocity) {
            _velocity = velocity;
        }

        [[nodiscard]] glm::vec2 getVelocity() const {
            return _velocity;
        }

    protected:
        TransformComponent& _transformComponent;
        bool _grounded = false;
        glm::vec2 _velocity = {0.0f, 0.0f};
    };
}
