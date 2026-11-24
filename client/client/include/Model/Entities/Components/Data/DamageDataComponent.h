#pragma once
#include <string>
#include "Model/Entities/Components/Component.h"


namespace client::model::entities::components {
    class DamageDataComponent: public Component {
    public:
        DamageDataComponent(
            float damage,
            uint64_t ignoreEntity
        ) { _damage = damage; _ignoreEntity = ignoreEntity; };

        ~DamageDataComponent() override = default;

        [[nodiscard]] float getDamage() const {return _damage; };
        [[nodiscard]] uint64_t getIgnoreEntity() const {return _ignoreEntity; };

    private:
        float _damage;
        uint64_t _ignoreEntity;
    };

}
