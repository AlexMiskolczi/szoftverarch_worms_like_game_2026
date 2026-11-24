#pragma once
#include "Model/Entities/Components/Component.h"
#include "glm/glm.hpp"

namespace client::model::entities {
    class Entity;
}

namespace client::model::entities::components {

    //TODO: Ujra tervezni, ha lesz időm rá.
    class AnimationComponent: public Component {
    public:
        explicit AnimationComponent() = default;
        ~AnimationComponent() override = default;

        virtual void update(float dt) = 0;
        virtual void setAnimationState(Entity& entity) = 0;
        [[nodiscard]] virtual float getOffsetX() const = 0;
        [[nodiscard]] virtual float getOffsetY() const = 0;
        [[nodiscard]] virtual glm::vec2 getSpriteSize() const = 0;
        [[nodiscard]] bool isFacingRight() const {
            return _facingRight;
        }

        void setFacingRight(bool value) {
            _facingRight = value;
        }

    protected:
        bool _facingRight = true;
    };

}
