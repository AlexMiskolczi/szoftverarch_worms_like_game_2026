#pragma once
#include <string>
#include "Model/Entities/Components/Component.h"


namespace client::model::entities::components {
    class DamageDataComponent: public Component {
    public:
        DamageDataComponent(
            float damage
        ) { _damage = damage; };

        ~DamageDataComponent() override = default;

        [[nodiscard]] float getDamage() const {return _damage; };

    private:
        float _damage;
    };

}
