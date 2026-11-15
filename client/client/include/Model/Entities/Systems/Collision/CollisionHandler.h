#pragma once
#include <algorithm>
#include <map>

#include "CollisionDetector.h"

namespace client::model::systems {
    class CollisionHandler {
    public:
        void handleCollision(const entities::systems::CollisionResult& collision);
    private:

        using Handler = void (*)(
            entities::Entity*,
            entities::Entity*,
            const entities::systems::CollisionPointInfo&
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
            }
        };


        static void handlePlayerProjectile(
            entities::Entity* player,
            entities::Entity* projectile,
            const entities::systems::CollisionPointInfo& collision
        );

        static void handlePlayerMap(
            entities::Entity* player,
            entities::Entity* map,
            const entities::systems::CollisionPointInfo& collision
        );

        static void handlePlayerBarrier(
            entities::Entity* player,
            entities::Entity* barrier,
            const entities::systems::CollisionPointInfo& collision
        );

        static void handleProjectileMap(
            entities::Entity* projectile,
            entities::Entity* map,
            const entities::systems::CollisionPointInfo& collision
        );
    };
}
