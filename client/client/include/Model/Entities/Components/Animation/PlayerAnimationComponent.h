#pragma once
#include <cstdint>
#include <unordered_map>
#include <cstdint>
#include "AnimationComponent.h"

namespace client::model::entities::components {

    class PlayerAnimationComponent: public AnimationComponent {
    public:
        enum class PlayerAnimationTypes: uint8_t {
            IDLE=1,
            WALK=2,
            JUMP=3,
            FALL=4,
            DIE=5,
        };


        struct PlayerAnimationStateDefinition {
            float offsetX;
            float offsetY;
            float tileSize;
            uint32_t tileCount;
            float duration;
            bool looped;
        };

        using PlayerAnimationDefinition = std::unordered_map<PlayerAnimationTypes, PlayerAnimationStateDefinition>;

        explicit PlayerAnimationComponent(const PlayerAnimationDefinition& animations);
        ~PlayerAnimationComponent() override = default;

        void update(float dt) override;
        void setAnimationState(Entity& entity) override;

        [[nodiscard]] float getOffsetX() const override;
        [[nodiscard]] float getOffsetY() const override;
        [[nodiscard]] glm::vec2 getSpriteSize() const override;
        [[nodiscard]] uint8_t getAnimationType() const;
        [[nodiscard]] float getAnimationTime() const;
        void setAnimationType(uint8_t type);
        void setAnimationTime(float time);


    private:
        PlayerAnimationDefinition _animations;
        float _currentAnimationTime = 0;
        PlayerAnimationTypes _selectedAnimationType = PlayerAnimationTypes::IDLE;

        float _offsetX = 0.0f;
        float _offsetY = 0.0f;
    };


}
