#pragma once
#include <string>
#include "Model/Entities/Components/Component.h"


namespace client::model::entities::components {
    class PlayerDataComponent: public Component {
    public:
        PlayerDataComponent(
            float maxHealth
        );

        ~PlayerDataComponent() override = default;

        [[nodiscard]] float getMaxHealth() const;
        [[nodiscard]] float getHealth() const;
        void setHealth(float newHealth);
        void damage(float damage);

    private:
        float _maxHealth;
        float _health;
    };

}
