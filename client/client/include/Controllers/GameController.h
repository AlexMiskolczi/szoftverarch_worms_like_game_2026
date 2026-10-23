#pragma once
#include "Views/ViewTypes.h"
#include <QObject>
#include <QString>
#include <glm/glm.hpp>

namespace client::window {
    class MainWindow;
}

namespace client::controllers {
    class GameController final : public QObject {
        Q_OBJECT
    public:
        explicit GameController(window::MainWindow* window, QObject* parent = nullptr);

    signals:
        void showOverlayRequested(views::OverlayId overlay);
        void hideOverlayRequested();

    public slots:
        void handleResumeGame();
        void handleForfeit();
        void startGame();
        void handleKeyPressed(Qt::Key key);
        void handleKeyReleased(Qt::Key key);

        void handleMousePressed(
            Qt::MouseButton button,
            glm::vec2 position
        );

        void handleMouseReleased(
            Qt::MouseButton button,
            glm::vec2 position
        );

        void handleMouseMoved(glm::vec2 position);

    private:
        bool _gamePaused = false;
        window::MainWindow* window_;
    };
}