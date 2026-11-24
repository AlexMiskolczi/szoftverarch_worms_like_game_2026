#include "Model/Entities/Components/Data/PlayerDataComponent.h"

namespace client::model::entities::components {
    PlayerDataComponent::PlayerDataComponent(float maxHealth) {
        _maxHealth = maxHealth;
        _health = maxHealth;
    }

    void PlayerDataComponent::damage(float damage) {
        _health -= damage;
        if (_health <= 0) {
            _health = 0;
        }
    }

    float PlayerDataComponent::getHealth() const {
        return _health;
    }

    float PlayerDataComponent::getMaxHealth() const {
        return _maxHealth;
    }

    void PlayerDataComponent::setHealth(float newHealth) {
        _health = newHealth;
    }
}
