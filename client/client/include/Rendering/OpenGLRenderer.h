#pragma once

#include <QOpenGLFunctions_3_3_Core>

namespace client::rendering {
    class OpenGLRenderer: protected QOpenGLFunctions_3_3_Core {

    public:
        void initialize();
        void resize(int width, int height);
        void render();
    };
}

