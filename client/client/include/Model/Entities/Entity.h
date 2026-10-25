#pragma once
#include <cstdint>

namespace client::model::entity {
    class Entity {
    public:
        Entity();
        ~Entity();
    private:
        uint64_t id;
        uint64_t textureId;
        uint64_t geometryId;
        // std::shared_ptr<void*> collider;
    };
}
