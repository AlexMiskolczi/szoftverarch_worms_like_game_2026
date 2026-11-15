#pragma once
#include <memory>
#include <optional>
#include "Model/Entities/Components/Component.h"
#include "Model/Entities/Components/Transform/TransformComponent.h"
#include "Model/Entities/Systems/Collision/CollisionDetector.h"


namespace client::model::entities::components {
    class RigidBodyComponent: public Component {
    public:
        RigidBodyComponent(systems::CollisionShape shape);
        ~RigidBodyComponent() override = default;

        systems::CollisionShape getShape() const;

        std::optional<systems::CollisionPointInfo> collide(
            const TransformComponent& transformComponentA,
            const TransformComponent& transformComponentB,
            const RigidBodyComponent& rigidBodyComponentB
        ) const;

    private:
        systems::CollisionShape _shape;
    };
}
