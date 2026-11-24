#pragma once

#include <cstdint>
#include <memory>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <stdexcept>
#include "Components/Component.h"

namespace client::model::entities {

    enum class EntityType {
        BACKGROUND = 1,
        MAP = 2,
        PLAYER = 3,
        WEAPON = 4,
        PROJECTILE = 5,
        BARRIER = 6,
        HITFIELD = 7
    };


    class Entity {
    public:
        using EntityId = uint64_t;
        static constexpr EntityId INVALID_ENTITY_ID = std::numeric_limits<EntityId>::max();

        explicit Entity(EntityId id, EntityType type, Entity* owner = nullptr) : _id(id), _type(type), _owner(owner) {}

        ~Entity() = default;

        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;

        Entity(Entity&&) noexcept = default;
        Entity& operator=(Entity&&) noexcept = default;

        EntityId getId() const {
            return _id;
        }

        EntityType getType() const {
            return _type;
        }

        bool hasOwner() const {
            return _owner != nullptr;
        }

        [[nodiscard]] Entity& getOwner() const {
            return *_owner;
        }

        void setOwner(Entity* owner) {
            _owner = owner;
        }


        template<typename T>
        T& addComponent(T& component) {
            static_assert(std::is_base_of_v<components::Component, T>);
            const auto type = std::type_index(typeid(T));

            auto [it, inserted] = _components.try_emplace(
                type,
                ComponentEntry{&component, nullptr}
            );

            if (!inserted) {
                throw std::runtime_error("Component already exists");
            }

            return component;
        }

        template<typename T, typename... Args>
        T& emplaceComponent(Args&&... args) {
            static_assert(std::is_base_of_v<components::Component, T>);
            const auto type = std::type_index(typeid(T));

            if (_components.contains(type)) {
                throw std::runtime_error("Component already exists");
            }

            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            T& ref = *component;

            ComponentEntry entry;
            entry.ptr = component.get();
            entry.owned = std::move(component);

            _components.emplace(type, std::move(entry));

            return ref;
        }

        template<typename T>
        T* getComponent() {
            static_assert(std::is_base_of_v<components::Component, T>);

            auto it = _components.find(std::type_index(typeid(T)));

            if (it != _components.end()) {
                return static_cast<T*>(it->second.ptr);
            }

            for (auto& [type, component] : _components) {
                if (auto* result = dynamic_cast<T*>(component.ptr)) {
                    return result;
                }
            }

            return nullptr;
        }

        template<typename T>
        const T* getComponent() const {
            static_assert(std::is_base_of_v<components::Component, T>);

            auto it = _components.find(std::type_index(typeid(T)));

            if (it != _components.end()) {
                return static_cast<const T*>(it->second.ptr);
            }

            for (const auto& [type, component] : _components) {
                if (auto* result = dynamic_cast<const T*>(component.ptr)) {
                    return result;
                }
            }

            return nullptr;
        }

        template<typename T>
        bool hasComponent() const {
            static_assert(std::is_base_of_v<components::Component, T>);

            return getComponent<T>() != nullptr;
        }

        template<typename T>
        bool removeComponent() {
            static_assert(std::is_base_of_v<components::Component, T>);
            return _components.erase(std::type_index(typeid(T))) > 0;
        }

    private:
        struct ComponentEntry {
            components::Component* ptr = nullptr;
            std::unique_ptr<components::Component> owned;
        };

        EntityId _id;
        Entity* _owner;
        EntityType _type;

        std::unordered_map<std::type_index,ComponentEntry> _components;
    };

}