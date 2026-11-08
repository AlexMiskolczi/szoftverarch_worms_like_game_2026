#include "Model/Entities/Components/Input/PlayerInputHandlerComponent.h"

namespace client::model::entities::components {
    PlayerInputHandlerComponent::PlayerInputHandlerComponent(MovementComponent &movementComponent, bool opponent):
    _movementComponent(movementComponent), _opponent(opponent) {}

    PlayerInputHandlerComponent::~PlayerInputHandlerComponent() {}

    void PlayerInputHandlerComponent::handleKeyEvent(const events::KeyEvent &keyEvent) {
        if (keyEvent.fromOpponent != _opponent)
            return;

        //This needs to be normalized before use
        auto direction = _movementComponent.getDirection();

        float toAdd = 1.0f;
        if (!keyEvent.pressed)
            toAdd = -1.0f;

        switch (keyEvent.key) {
            case events::Key::KEY_A: {
                direction.x -= toAdd;
                break;
            };
            case events::Key::KEY_D: {
                direction.x += toAdd;
                break;
            };
            case events::Key::KEY_W: {
                direction.y += toAdd;
                break;
            };
            case events::Key::KEY_S: {
                direction.y -= toAdd;
                break;
            };
        }

        _movementComponent.setDirection(direction);
    }
}
