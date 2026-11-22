#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <optional>
#include <variant>
#include <glm/glm.hpp>
#include "model/Event/EventTypes.h" // Igazítsd az elérési utat!

namespace client::networking {

    class PacketBuffer {
    public:
        std::vector<uint8_t> data;
        size_t readPos = 0;

        PacketBuffer() = default;
        PacketBuffer(const uint8_t* ptr, size_t size) : data(ptr, ptr + size) {}

        template<typename T>
        void write(const T& val) {
            static_assert(std::is_trivially_copyable_v<T>, "Csak POD tipus irhato kozvetlenul!");
            const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&val);
            data.insert(data.end(), ptr, ptr + sizeof(T));
        }

        void writeVec2(const glm::vec2& v) {
            write(v.x);
            write(v.y);
        }

        void writeString(const std::string& str) {
            uint16_t len = static_cast<uint16_t>(str.size());
            write(len);
            data.insert(data.end(), str.begin(), str.end());
        }

        template<typename T>
        bool read(T& out) {
            static_assert(std::is_trivially_copyable_v<T>, "Csak POD tipus olvasato kozvetlenul!");
            if (readPos + sizeof(T) > data.size()) return false;
            std::memcpy(&out, data.data() + readPos, sizeof(T));
            readPos += sizeof(T);
            return true;
        }

        bool readVec2(glm::vec2& out) {
            return read(out.x) && read(out.y);
        }

        bool readString(std::string& out) {
            uint16_t len = 0;
            if (!read(len)) return false;
            if (readPos + len > data.size()) return false;
            out.assign(reinterpret_cast<const char*>(data.data() + readPos), len);
            readPos += len;
            return true;
        }
    };

    // --- KÜLDÉS: NetworkEvent -> Bájttömb ---
    inline std::vector<uint8_t> serializeEvent(const model::events::NetworkEvent& event) {
        using namespace model::events;
        PacketBuffer buf;
        buf.write<uint8_t>(static_cast<uint8_t>(event.index()));

        std::visit([&buf](const auto& ev) {
            using T = std::decay_t<decltype(ev)>;

            if constexpr (std::is_same_v<T, SpawnProjectileEvent>) {
                buf.writeVec2(ev.startPosition);
                buf.writeVec2(ev.direction);
                buf.write(ev.velocity);
                buf.write(ev.ignoreEntity);
                buf.write(ev.damage);
                buf.writeString(ev.texture);
            }
            else if constexpr (std::is_same_v<T, SpawnHitFieldEvent>) {
                buf.writeVec2(ev.startPosition);
                buf.write(ev.radius);
                buf.write(ev.ignoreEntity);
                buf.write(ev.damage);
            }
            else if constexpr (std::is_same_v<T, DestroyEntityEvent>) {
                buf.write(ev.entityId);
            }
            else if constexpr (std::is_same_v<T, SpawnWeaponEvent>) {
                buf.writeVec2(ev.position);
                buf.write(ev.weaponId);
                buf.write(ev.entityId);
            }
            else if constexpr (std::is_same_v<T, PlayerEntitySnapshotEvent>) {
                buf.write(ev.entityId);
                buf.writeVec2(ev.position);
                buf.write(ev.health);
                buf.write(ev.currentAnimationTime);
                buf.write(ev.animationType);
                buf.write(ev.facingRight);
                buf.write(ev.weaponAnimationTime);
                buf.write(ev.weaponAnimationType);
            }
            else if constexpr (std::is_same_v<T, WeaponPickupEvent>) {
                buf.write(ev.playerEntityId);
                buf.write(ev.weaponEntityId);
            }
            else if constexpr (std::is_same_v<T, CharacterSelectedEvent>) {
                buf.write(ev.characterIndex);
                buf.write(ev.speed);
                buf.write(ev.jumpSpeed);
                buf.write(ev.health);
            }
            else if constexpr (std::is_same_v<T, ReadyEvent>) {
                buf.write(ev.playerId);
            }
            else if constexpr (std::is_same_v<T, StartRoundEvent>) {
                buf.write(ev.playerId);
            }
            else if constexpr (std::is_same_v<T, EndRoundEvent>) {
                buf.write(ev.playerId);
            }
            else if constexpr (std::is_same_v<T, EndGameEvent>) {
                buf.write(ev.win);
            }
            else if constexpr (std::is_same_v<T, InitEvent>) {
                buf.write(ev.playerEntityId);
                buf.write(ev.playerCharacterIndex);
                buf.writeVec2(ev.playerPosition);
                buf.write(ev.opponentEntityId);
                buf.write(ev.opponentCharacterIndex);
                buf.writeVec2(ev.opponentPosition);
            }
            }, event);

        return buf.data;
    }

    // --- FOGADÁS: Bájttömb -> NetworkEvent ---
    inline std::optional<model::events::NetworkEvent> deserializeEvent(const uint8_t* data, size_t size) {
        using namespace model::events;
        PacketBuffer buf(data, size);

        uint8_t typeIndex = 255;
        if (!buf.read(typeIndex)) return std::nullopt;

        switch (typeIndex) {
        case 0: {
            SpawnProjectileEvent ev;
            if (buf.readVec2(ev.startPosition) && buf.readVec2(ev.direction) &&
                buf.read(ev.velocity) && buf.read(ev.ignoreEntity) &&
                buf.read(ev.damage) && buf.readString(ev.texture))
                return ev;
            break;
        }
        case 1: {
            SpawnHitFieldEvent ev;
            if (buf.readVec2(ev.startPosition) && buf.read(ev.radius) &&
                buf.read(ev.ignoreEntity) && buf.read(ev.damage))
                return ev;
            break;
        }
        case 2: {
            DestroyEntityEvent ev;
            if (buf.read(ev.entityId)) return ev;
            break;
        }
        case 3: {
            SpawnWeaponEvent ev;
            if (buf.readVec2(ev.position) && buf.read(ev.weaponId) && buf.read(ev.entityId))
                return ev;
            break;
        }
        case 4: {
            PlayerEntitySnapshotEvent ev;
            if (buf.read(ev.entityId) && buf.readVec2(ev.position) &&
                buf.read(ev.health) && buf.read(ev.currentAnimationTime) &&
                buf.read(ev.animationType) && buf.read(ev.facingRight) &&
                buf.read(ev.weaponAnimationTime) && buf.read(ev.weaponAnimationType))
                return ev;
            break;
        }
        case 5: {
            WeaponPickupEvent ev;
            if (buf.read(ev.playerEntityId) && buf.read(ev.weaponEntityId))
                return ev;
            break;
        }
        case 6: {
            CharacterSelectedEvent ev;
            if (buf.read(ev.characterIndex) && buf.read(ev.speed) &&
                buf.read(ev.jumpSpeed) && buf.read(ev.health))
                return ev;
            break;
        }
        case 7: {
            ReadyEvent ev;
            if (buf.read(ev.playerId)) return ev;
            break;
        }
        case 8: {
            StartRoundEvent ev;
            if (buf.read(ev.playerId)) return ev;
            break;
        }
        case 9: {
            EndRoundEvent ev;
            if (buf.read(ev.playerId)) return ev;
            break;
        }
        case 10: {
            EndGameEvent ev;
            if (buf.read(ev.win)) return ev;
            break;
        }
        case 11: {
            InitEvent ev;
            if (buf.read(ev.playerEntityId) && buf.read(ev.playerCharacterIndex) &&
                buf.readVec2(ev.playerPosition) && buf.read(ev.opponentEntityId) &&
                buf.read(ev.opponentCharacterIndex) && buf.readVec2(ev.opponentPosition))
                return ev;
            break;
        }
        }
        return std::nullopt;
    }

}