#pragma once
#include <algorithm>
#include <map>

#include "CollisionDetector.h"
#include "Model/Event/EventReactor.h"

namespace client::model::event {
    class EventReactor;
}

namespace client::model::systems {
    class CollisionHandler {
    public:
        void handleCollision(const entities::systems::CollisionResult& collision, const event::EventReactor& eventReactor);
    private:
        using Handler = void (*)(
            entities::Entity*,
            entities::Entity*,
            const entities::systems::CollisionPointInfo&,
            const event::EventReactor&
        );

        using Key = std::pair<entities::EntityType, entities::EntityType>;
        static Key makeKey(entities::EntityType a, entities::EntityType b);

        struct HandlerEntry {
            entities::EntityType first;
            Handler handler;
        };

        std::map<Key, HandlerEntry> _handlers = {
            {
                makeKey(entities::EntityType::PLAYER, entities::EntityType::MAP),
                {entities::EntityType::PLAYER, &CollisionHandler::handlePlayerMap}
            },
            {
                makeKey(entities::EntityType::PROJECTILE, entities::EntityType::MAP),
                {entities::EntityType::PROJECTILE, &CollisionHandler::handleProjectileMap}
            },
            {
                makeKey(entities::EntityType::PROJECTILE, entities::EntityType::PLAYER),
                {entities::EntityType::PLAYER, &CollisionHandler::handlePlayerProjectile}
            },
            {
                makeKey(entities::EntityType::BARRIER, entities::EntityType::PLAYER),
                {entities::EntityType::PLAYER, &CollisionHandler::handlePlayerBarrier}
            },
            {
                makeKey(entities::EntityType::WEAPON, entities::EntityType::PLAYER),
                {entities::EntityType::PLAYER, &CollisionHandler::handlePlayerWeapon}
            },
            {
                makeKey(entities::EntityType::HITFIELD, entities::EntityType::PLAYER),
                {entities::EntityType::PLAYER, &CollisionHandler::handlePlayerHitField}
            }
        };


        static void handlePlayerProjectile(
            entities::Entity* player,
            entities::Entity* projectile,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );

        static void handlePlayerMap(
            entities::Entity* player,
            entities::Entity* map,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );

        static void handlePlayerBarrier(
            entities::Entity* player,
            entities::Entity* barrier,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );

        static void handleProjectileMap(
            entities::Entity* projectile,
            entities::Entity* map,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );

        static void handlePlayerWeapon(
            entities::Entity* player,
            entities::Entity* weapon,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );

        static void handlePlayerHitField(
            entities::Entity* player,
            entities::Entity* hitField,
            const entities::systems::CollisionPointInfo& collision,
            const event::EventReactor& eventReactor
        );
    };
}
