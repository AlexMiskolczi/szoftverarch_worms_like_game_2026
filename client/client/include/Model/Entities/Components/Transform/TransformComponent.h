#pragma once
#include <glm/glm.hpp>
#include "Model/Entities/Components/Component.h"


namespace client::model::entities::components {
    class TransformComponent: public Component {
    public:
        explicit TransformComponent();
        ~TransformComponent() override = default;

        glm::mat4 getTransform() const;
        glm::vec2 getPosition() const;
        glm::vec2 getScale() const;

        void setPosition(const glm::vec2& position);
        void setRotation(float rotation);
        void setScale(const glm::vec2& scale);

    private:
        glm::vec2 _position;
        glm::vec2 _scale;
        float _rotation;
    };
}
