#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include <stdio.h>
#include <variant>
namespace client::model::events {

    enum class Key: uint32_t {
        KEY_A = 1,
        KEY_D = 2,
        KEY_W = 3,
        KEY_S = 4,
    };

    enum class MouseButton: uint32_t {
        MOUSE_LEFT = 1,
        MOUSE_RIGHT = 2,
    };

    struct KeyEvent {
        Key key;
        bool pressed;
    };

    struct MouseEvent {
        MouseButton button;
        glm::vec2 point;
    };


    struct SpawnProjectileEvent {
        glm::vec2 startPosition;
        glm::vec2 direction;
        float velocity;
        uint64_t ignoreEntity;
        float damage;
        std::string texture;
    };

    struct SpawnHitFieldEvent {
        glm::vec2 startPosition;
        float radius;
        uint64_t ignoreEntity;
        float damage;
    };

    struct DestroyEntityEvent {
        uint64_t entityId;
    };


    struct SpawnWeaponEvent {
        glm::vec2 position;
        uint32_t weaponId;
        uint64_t entityId;
    };

    struct InitEvent {
        uint64_t playerEntityId;
        uint32_t playerCharacterIndex;
        glm::vec2 playerPosition;
        uint64_t opponentEntityId;
        uint32_t opponentCharacterIndex;
        glm::vec2 opponentPosition;
    };

    struct PlayerEntitySnapshotEvent {
        uint64_t entityId;
        glm::vec2 position;
        float health;
        float currentAnimationTime;
        uint8_t animationType;
        bool facingRight;

        float weaponAnimationTime = std::numeric_limits<float>::max();
        uint8_t weaponAnimationType = std::numeric_limits<uint8_t>::max();
    };

    struct WeaponPickupEvent {
        uint64_t playerEntityId;
        uint64_t weaponEntityId;
    };


    struct CharacterSelectedEvent {
        uint32_t characterIndex;
        float speed;
        float jumpSpeed;
        float health;
    };

    struct ReadyEvent {
        uint64_t playerId;
    };

    struct StartRoundEvent {
        uint64_t playerId;
    };

    struct EndRoundEvent {
        uint64_t playerId;
    };

    struct EndGameEvent {
        bool win;
    };
    struct InitEvent {
        uint64_t playerEntityId;
        uint32_t playerCharacterIndex;
        glm::vec2 playerPosition;
        uint64_t opponentEntityId;
        uint32_t opponentCharacterIndex;
        glm::vec2 opponentPosition;
    };

    using NetworkEvent = std::variant<
        SpawnProjectileEvent,
        SpawnHitFieldEvent,
        DestroyEntityEvent,
        SpawnWeaponEvent,
        PlayerEntitySnapshotEvent,
        WeaponPickupEvent,
        CharacterSelectedEvent,
        ReadyEvent,
        StartRoundEvent,
        EndRoundEvent,
        EndGameEvent,
		InitEvent
    >;


}
