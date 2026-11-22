#pragma once
#include "Model/Entities/Components/Input/InputHandlerComponent.h"
#include "Model/Entities/Components/Movement/MovementComponent.h"

namespace client::model::entities::components {
    class PlayerInputHandlerComponent : public InputHandlerComponent {
    public:
        PlayerInputHandlerComponent(MovementComponent& movementComponent);
        ~PlayerInputHandlerComponent() override;
    protected:
        void handleKeyEvent(const events::KeyEvent &keyEvent) override;
        void handleMouseEvent(const events::MouseEvent &mouseEvent) override {};
    private:
        MovementComponent& _movementComponent;
    };
}
