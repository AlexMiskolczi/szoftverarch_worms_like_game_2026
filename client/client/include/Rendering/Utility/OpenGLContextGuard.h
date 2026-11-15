#pragma once
#include "Views/Widgets/OpenGLWidget.h"

namespace client::rendering::utility {
    class OpenGLContextGuard {
    public:
        explicit OpenGLContextGuard(QOpenGLWidget& widget): _widget(widget) {
            _widget.makeCurrent();
        }

        ~OpenGLContextGuard() {
            _widget.doneCurrent();
        }

        OpenGLContextGuard(const OpenGLContextGuard&) = delete;
        OpenGLContextGuard& operator=(const OpenGLContextGuard&) = delete;

    private:
        QOpenGLWidget& _widget;
    };
}


