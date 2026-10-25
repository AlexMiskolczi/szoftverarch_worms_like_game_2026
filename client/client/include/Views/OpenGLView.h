#pragma once

#include "Views/BaseView.h"
#include <glm/glm.hpp>


namespace client::views::widgets {
    class OpenGLWidget;
}

namespace client::views::overlays {
    class PauseOverlay;
}

namespace client::views {

    class OpenGLView final : public BaseView {
        Q_OBJECT

    public:
        explicit OpenGLView(QWidget* parent = nullptr);

        ViewId viewId() const override {
            return ViewId::Game;
        }

    signals:
        void forfeit();
        void resumeGame();
        void keyPressed(Qt::Key key);
        void keyReleased(Qt::Key key);
        void mousePressed(Qt::MouseButton button, glm::vec2 position);
        void mouseReleased(Qt::MouseButton button, glm::vec2 position);
        void mouseMoved(glm::vec2 position);

    public slots:
        void activate() override;
        void deactivate() override;
        void showOverlay(OverlayId overlay) override;
        void hideOverlay() override;

    private:
        widgets::OpenGLWidget* _openGLWidget = nullptr;
        overlays::PauseOverlay* _pauseOverlay = nullptr;
    };

}