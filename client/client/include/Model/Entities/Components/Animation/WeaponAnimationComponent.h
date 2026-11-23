#pragma once
#include <cstdint>
#include <unordered_map>
#include "AnimationComponent.h"
#include "Model/Event/EventReactor.h"


namespace client::model::entities::components {

    class WeaponAnimationComponent: public AnimationComponent {
    public:
        enum class WeaponAnimationTypes: uint8_t {
            IDLE=1,
            FIRE=2,
            DESTROY=3,
        };


        struct WeaponAnimationStateDefinition {
            float offsetX;
            float offsetY;
            float tileSize;
            uint32_t tileCount;
            float duration;
            bool looped;
        };

        using WeaponAnimationDefinition = std::unordered_map<WeaponAnimationTypes, WeaponAnimationStateDefinition>;

        explicit WeaponAnimationComponent(
            const WeaponAnimationDefinition& animations,
            const event::EventReactor& eventReactor,
            Entity& entity
        );
        ~WeaponAnimationComponent() override = default;

        void update(float dt) override;
        void setAnimationState(Entity& entity) override {};
        void setAnimationState(WeaponAnimationTypes type);

        [[nodiscard]] float getOffsetX() const override;
        [[nodiscard]] float getOffsetY() const override;
        [[nodiscard]] glm::vec2 getSpriteSize() const override;
        [[nodiscard]] uint8_t getAnimationType() const;
        [[nodiscard]] float getAnimationTime() const;
        void setAnimationType(uint8_t type);
        void setAnimationTime(float time);


    private:
        Entity& _entity;
        event::EventReactor::Sender _eventSender;
        WeaponAnimationDefinition _animations;
        float _currentAnimationTime = 0;
        WeaponAnimationTypes _selectedAnimationType = WeaponAnimationTypes::IDLE;

        float _offsetX = 0.0f;
        float _offsetY = 0.0f;
    };


}
