#pragma once
#include "InputHandlerComponent.h"
#include "Model/Entities/Entity.h"


namespace client::model::entities::components {

    class WeaponInputHandlerComponent : public InputHandlerComponent {
    public:
        WeaponInputHandlerComponent(
            Entity& entity,
            const event::EventReactor& reactor,
            bool opponent = false
        ): _entity{entity}, _opponent {opponent}, _eventSender(reactor.sender()) {}

        ~WeaponInputHandlerComponent() override = default;

    protected:
        void handleKeyEvent(const events::KeyEvent &keyEvent) override {};
        void handleMouseEvent(const events::MouseEvent &mouseEvent) override;

    private:
        Entity& _entity;
        bool _opponent;
        event::EventReactor::Sender _eventSender;
    };

}
