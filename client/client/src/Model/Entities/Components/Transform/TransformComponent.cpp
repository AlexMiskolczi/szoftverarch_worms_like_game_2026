#include "Model/Entities/Components/Transform/TransformComponent.h"
#include <glm/ext/matrix_transform.hpp>

namespace client::model::entities::components {
    TransformComponent::TransformComponent() {
        _position = {0.0f,0.0f};
        _rotation = 0.0f;
        _scale = {1.0f, 1.0f};
    }

    glm::mat4 TransformComponent::getTransform() const {
        auto translation = glm::translate(glm::identity<glm::mat4>(), {_position, 0.0f});
        auto rotation = glm::rotate(translation, _rotation, glm::vec3(0.0f, 0.0f, 1.0f));
        auto final = glm::scale(rotation, {_scale, 1.0f});

        return final;
    }

    glm::vec2 TransformComponent::getPosition() const {
        return _position;
    }

    glm::vec2 TransformComponent::getScale() const {
        return _scale;
    }

    void TransformComponent::setPosition(const glm::vec2 &position){
        _position = position;
    }

    void TransformComponent::setRotation(float rotation) {
        _rotation = rotation;
    }

    void TransformComponent::setScale(const glm::vec2 &scale) {
        _scale = scale;
    }
}
