#include "Model/Entities/Components/Movement/MovementComponent.h"


namespace client::model::entities::components {
    MovementComponent::MovementComponent() {
        _direction = {0.0f, 0.0f};
    }

    glm::vec2 MovementComponent::getDirection() {
        return _direction;
    }

    void MovementComponent::setDirection(glm::vec2 newDirection) {
        _direction = newDirection;
    }
}
