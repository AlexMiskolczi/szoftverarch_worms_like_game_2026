#pragma once
#include <cstdint>
#include <unordered_map>
#include "AnimationComponent.h"
#include "Model/Event/EventReactor.h"


namespace client::model::entities::components {

    class ProjectileAnimationComponent: public AnimationComponent {
    public:
        enum class ProjectileAnimationTypes {
            IDLE=1,
            DESTROY=2,
        };


        struct ProjectileAnimationStateDefinition {
            float offsetX;
            float offsetY;
            float tileSize;
            uint32_t tileCount;
            float duration;
            bool looped;
        };

        using ProjectileAnimationDefinition = std::unordered_map<ProjectileAnimationTypes, ProjectileAnimationStateDefinition>;

        explicit ProjectileAnimationComponent(
            const ProjectileAnimationDefinition& animations,
            const event::EventReactor& eventReactor,
            Entity& entity
        );
        ~ProjectileAnimationComponent() override = default;

        void update(float dt) override;
        void setAnimationState(Entity& entity) override {};
        void setAnimationState(ProjectileAnimationTypes type);

        [[nodiscard]] float getOffsetX() const override;
        [[nodiscard]] float getOffsetY() const override;
        [[nodiscard]] glm::vec2 getSpriteSize() const override;


    private:
        Entity& _entity;
        event::EventReactor::Sender _eventSender;
        ProjectileAnimationDefinition _animations;
        float _currentAnimationTime = 0;
        ProjectileAnimationTypes _selectedAnimationType = ProjectileAnimationTypes::IDLE;

        float _offsetX = 0.0f;
        float _offsetY = 0.0f;
    };


}
