#pragma once
#include "InputHandlerComponent.h"
#include "Model/Entities/Entity.h"


namespace client::model::entities::components {

    class WeaponInputHandlerComponent : public InputHandlerComponent {
    public:
        WeaponInputHandlerComponent(
            Entity& entity,
            const event::EventReactor& reactor
        ): _entity{entity}, _eventSender(reactor.sender()) {}

        ~WeaponInputHandlerComponent() override = default;

    protected:
        void handleKeyEvent(const events::KeyEvent &keyEvent) override {};
        void handleMouseEvent(const events::MouseEvent &mouseEvent) override;

    private:
        Entity& _entity;
        event::EventReactor::Sender _eventSender;
    };

}
