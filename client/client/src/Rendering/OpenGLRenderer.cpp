#include "Rendering/OpenGLRenderer.h"

namespace client::rendering {
    void OpenGLRenderer::initialize() {
        initializeOpenGLFunctions();
        glEnable(GL_DEPTH_TEST);
    }

    void OpenGLRenderer::resize(int width, int height) {
        glViewport(0, 0, width, height);
    }

    void OpenGLRenderer::render() {
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}

