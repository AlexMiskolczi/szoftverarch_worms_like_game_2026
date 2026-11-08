#pragma once
#include "Model/Entities/Components/Component.h"
#include "Model/Event/EventReactor.h"
#include "Model/Event/EventTypes.h"

namespace client::model::entities::components {
    class InputHandlerComponent : public Component {
    public:
        InputHandlerComponent() = default;
        virtual ~InputHandlerComponent() = default;

        InputHandlerComponent(const InputHandlerComponent&) = delete;
        InputHandlerComponent(InputHandlerComponent&&) = delete;
        InputHandlerComponent& operator=(const InputHandlerComponent&) = delete;
        InputHandlerComponent& operator=(InputHandlerComponent&&) = delete;

        void subscribe(event::EventReactor& eventReactor) {
            _subscription1.reset();
            _subscription2.reset();

            _subscription1 = eventReactor.subscribe<events::KeyEvent>(
                [this](const events::KeyEvent& event) {
                    handleKeyEvent(event);
                }
            );

            _subscription2 = eventReactor.subscribe<events::MouseEvent>(
                [this](const events::MouseEvent& event) {
                    handleMouseEvent(event);
                }
            );
        }

        void unsubscribe() {
            _subscription1.reset();
            _subscription2.reset();
        }

    protected:
        virtual void handleKeyEvent(const events::KeyEvent& keyEvent) = 0;
        virtual void handleMouseEvent(const events::MouseEvent& mouseEvent) = 0;

    private:
        event::EventReactor::Subscription _subscription1;
        event::EventReactor::Subscription _subscription2;
    };
}
