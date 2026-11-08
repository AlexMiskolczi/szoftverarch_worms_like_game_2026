#include "Model/Entities/Components/Data/WeaponStateComponent.h"
#include "Model/Entities/Components/Animation/WeaponAnimationComponent.h"


namespace client::model::entities::components {
    WeaponStateComponent::WeaponStateComponent(
        float damage,
        bool melee,
        const std::string &projectileTexture,
        float projectileSpeed,
        float projectileCooldown,
        uint32_t useCount
    ): Component() {
        _melee = melee;
        _projectileTexture = projectileTexture;
        _projectileSpeed = projectileSpeed;
        _projectileCooldown = projectileCooldown;
        _damage = damage;
        _cooldownUntilNextShot = 0.0f;
        _useCount = useCount;
    }


    void WeaponStateComponent::update(float dt) {
        if (_cooldownUntilNextShot > 0.0f) {
            _cooldownUntilNextShot -= dt;
            if (_cooldownUntilNextShot < 0.0f) {
                _cooldownUntilNextShot = 0.0f;
            }
        }
    }

    float WeaponStateComponent::getDamage() const {
        return _damage;
    }

    float WeaponStateComponent::getProjectileSpeed() const {
        return _projectileSpeed;
    }

    std::string WeaponStateComponent::getProjectileTexture() const {
        return _projectileTexture;
    }

    uint32_t WeaponStateComponent::getUseCount() const {
        return _useCount;
    }

    bool WeaponStateComponent::isMelee() const {
        return _melee;
    }

    bool WeaponStateComponent::canShot() const {
        return _cooldownUntilNextShot <= 0.0f && _useCount > 0;
    }

    void WeaponStateComponent::signalShot() {
        _cooldownUntilNextShot = _projectileCooldown;
        _useCount--;
    }
}
