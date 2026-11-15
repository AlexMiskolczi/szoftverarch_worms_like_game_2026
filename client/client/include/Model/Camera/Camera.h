#pragma once
#include <glm/glm.hpp>

namespace client::model::camera {

    class Camera {
    public:
        Camera(float worldSizeX, float worldSizeY);
        ~Camera() = default;

        glm::mat4 getP() const;
        glm::mat4 getV() const;

        glm::mat4 getInvP() const;
        glm::mat4 getInvV() const;

    private:
        float _worldSizeX, _worldSizeY;
        glm::mat4 _p;
        glm::mat4 _v;
        glm::mat4 _invP;
        glm::mat4 _invV;
    };

}
