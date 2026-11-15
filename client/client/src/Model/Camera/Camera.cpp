#include "Model/Camera/Camera.h"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

namespace client::model::camera {
    Camera::Camera(float worldSizeX, float worldSizeY) {
        _worldSizeX = worldSizeX;
        _worldSizeY = worldSizeY;

        _p = glm::ortho(
            -_worldSizeX / 2.0f,
            _worldSizeX / 2.0f,
            -_worldSizeY / 2.0f,
            _worldSizeY / 2.0f,
            -1.0f,
            1.0f
        );

        _invP = glm::inverse(_p);

        _v = glm::identity<glm::mat4>();
        _invV = glm::inverse(_v);
    }

    glm::mat4 Camera::getV() const {
        return _v;
    }

    glm::mat4 Camera::getP() const {
        return _p;
    }

    glm::mat4 Camera::getInvV() const {
        return _invV;
    }

    glm::mat4 Camera::getInvP() const {
        return _invP;
    }
}
