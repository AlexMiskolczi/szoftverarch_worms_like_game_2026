#pragma once
#include <cstdint>
#include <glm/glm.hpp>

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
        bool fromOpponent;
    };

    struct MouseEvent {
        MouseButton button;
        glm::vec2 point;
        bool fromOpponent;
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



}
