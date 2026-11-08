#pragma once
#include <glm/vec2.hpp>

#include "Model/Entities/Components/Component.h"

namespace client::model::entities::components {
    class MovementComponent : public Component {
    public:
        MovementComponent();
        ~MovementComponent() override = default;

        void setDirection(glm::vec2 newDirection);
        glm::vec2 getDirection();

    private:
        glm::vec2 _direction;
    };
}
