#pragma once
#include <string>
#include "Model/Entities/Components/Component.h"


namespace client::model::entities::components {
    class WeaponAnimationComponent;

    class WeaponStateComponent: public Component {
    public:
        WeaponStateComponent(
            float damage,
            bool melee,
            const std::string &projectileTexture,
            float projectileSpeed,
            float projectileCooldown,
            uint32_t useCount
        );

        ~WeaponStateComponent() override = default;

        void update(float dt);
        [[nodiscard]] float getDamage() const;
        [[nodiscard]] float getProjectileSpeed() const;
        [[nodiscard]] std::string getProjectileTexture() const;
        [[nodiscard]] uint32_t getUseCount() const;
        bool isMelee() const;

        void signalShot();
        bool canShot() const;

    private:
        float _damage;
        bool _melee;
        std::string _projectileTexture;
        float _projectileSpeed;
        float _projectileCooldown;
        float _cooldownUntilNextShot;
        uint32_t _useCount;
    };

}
