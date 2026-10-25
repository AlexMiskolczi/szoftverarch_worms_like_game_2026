#include "Controllers/GameController.h"
#include "Window/MainWindow.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"


namespace client::controllers {
    GameController::GameController(window::MainWindow* window, QObject* parent) : QObject(parent), window_(window) {
        connect(
            window_->openGLView(),
            &views::OpenGLView::resumeGame,
            this,
            &GameController::handleResumeGame
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::forfeit,
            this,
            &GameController::handleForfeit
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::keyPressed,
            this,
            &GameController::handleKeyPressed
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::keyReleased,
            this,
            &GameController::handleKeyReleased
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::mousePressed,
            this,
            &GameController::handleMousePressed
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::mouseReleased,
            this,
            &GameController::handleMouseReleased
        );

        connect(
            window_->openGLView(),
            &views::OpenGLView::mouseMoved,
            this,
            &GameController::handleMouseMoved
        );

        connect(
            this,
            &GameController::showOverlayRequested,
            window_->openGLView(),
            &views::OpenGLView::showOverlay
        );

        connect(
            this,
            &GameController::hideOverlayRequested,
            window_->openGLView(),
            &views::OpenGLView::hideOverlay
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::startGame,
            this,
            &GameController::startGame
        );
    }

    
    void GameController::handleResumeGame() {
        _gamePaused = false;
        emit hideOverlayRequested();
    }

    void GameController::handleForfeit() {
        _gamePaused = false;
    }

    void GameController::startGame() {
        //TODO: Logika a játék indítéáshoz, navigáció az APP controller feladata.
    }

    void GameController::handleKeyPressed(Qt::Key key) {}

    void GameController::handleKeyReleased(Qt::Key key) {
        if (key == Qt::Key::Key_Escape && !_gamePaused) {
            _gamePaused = !_gamePaused;
            emit showOverlayRequested(views::OverlayId::Pause);
        }
        else if (key == Qt::Key::Key_Escape && _gamePaused) {
            _gamePaused = !_gamePaused;
            emit hideOverlayRequested();
        }
    }

    void GameController::handleMousePressed(Qt::MouseButton button,glm::vec2 position) {}

    void GameController::handleMouseReleased(Qt::MouseButton button, glm::vec2 position) {}

    void GameController::handleMouseMoved(glm::vec2 position) {}
}


