#include "Views/Widgets/OpenGLWidget.h"
#include "Rendering/OpenGLRenderer.h"


namespace client::views::widgets {


    OpenGLWidget::OpenGLWidget(QWidget* parent) : QOpenGLWidget(parent) {
        setFocusPolicy(Qt::StrongFocus);
        setMouseTracking(true);
    }

    OpenGLWidget::~OpenGLWidget() {
        makeCurrent();
        _renderer.reset();
        doneCurrent();
    }

    void OpenGLWidget::initializeGL() {
        _renderer = std::make_unique<rendering::OpenGLRenderer>();
        _renderer->initialize();
    }

    void OpenGLWidget::resizeGL(int width, int height) {
        if (_renderer) {
            _renderer->resize(width, height);
        }
    }

    void OpenGLWidget::paintGL() {
        if (_renderer) {
            _renderer->render();
        }
    }

    void OpenGLWidget::keyPressEvent(QKeyEvent* event) {
        if (event->isAutoRepeat())
            return;
        if (event->key() == Qt::Key_Escape)
            return;

        emit keyPressed(static_cast<Qt::Key>(event->key()));
    }

    void OpenGLWidget::keyReleaseEvent(QKeyEvent* event) {
        if (event->isAutoRepeat())
            return;
        if (event->key() == Qt::Key_Escape)
            return;

        emit keyReleased(static_cast<Qt::Key>(event->key()));
    }

    void OpenGLWidget::mousePressEvent(QMouseEvent* event) {
        emit mousePressed(
            event->button(),
            glm::vec2(event->position().x(), event->position().y())
        );
    }

    void OpenGLWidget::mouseReleaseEvent(QMouseEvent* event) {
        emit mouseReleased(
            event->button(),
            glm::vec2(event->position().x(), event->position().y())
        );
    }

    void OpenGLWidget::mouseMoveEvent(QMouseEvent* event) {
        emit mouseMoved(glm::vec2(event->position().x(), event->position().y()));
    }

}