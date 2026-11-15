#include "Model/Entities/Components/Body/RigidBodyComponent.h"

namespace client::model::entities::components {
    RigidBodyComponent::RigidBodyComponent(
        systems::CollisionShape shape
    ): _shape(std::move(shape)) {}

    systems::CollisionShape RigidBodyComponent::getShape() const {
        return _shape;
    }

    std::optional<systems::CollisionPointInfo> RigidBodyComponent::collide(
        const TransformComponent &transformComponentA,
        const TransformComponent &transformComponentB,
        const RigidBodyComponent &rigidBodyComponentB
    ) const {
           return systems::CollisionDetector::detect(
               _shape,
               transformComponentA,
               rigidBodyComponentB._shape,
               transformComponentB
           );
    }
}
