#include "Controllers/GameController.h"

#include "Controllers/AppController.h"
#include "Model/Event/EventTypes.h"
#include "Window/MainWindow.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"


namespace client::controllers {
    GameController::GameController(window::MainWindow* window, AppController& appController,  QObject* parent) :
    QObject(parent), _window(window), _renderState(std::make_shared<dto::RenderState>()), _appController(appController) {
        connect(
            _window->openGLView(),
            &views::OpenGLView::resumeGame,
            this,
            &GameController::handleResumeGame
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::forfeit,
            this,
            &GameController::handleForfeit
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::keyPressed,
            this,
            &GameController::handleKeyPressed
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::keyReleased,
            this,
            &GameController::handleKeyReleased
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::mousePressed,
            this,
            &GameController::handleMousePressed
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::mouseReleased,
            this,
            &GameController::handleMouseReleased
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::mouseMoved,
            this,
            &GameController::handleMouseMoved
        );

        connect(
            this,
            &GameController::showOverlayRequested,
            _window->openGLView(),
            &views::OpenGLView::showOverlay
        );

        connect(
            this,
            &GameController::hideOverlayRequested,
            _window->openGLView(),
            &views::OpenGLView::hideOverlay
        );

        connect(
            this,
            &GameController::loadRenderItems,
            _window->openGLView(),
            &views::OpenGLView::loadRenderItems,
            Qt::QueuedConnection
        );

        connect(
            _window->openGLView(),
            &views::OpenGLView::loadingFinished,
            this,
            &GameController::handleLoadFinished
        );

        _renderState->store(nullptr, std::memory_order::release);
        _window->openGLView()->setRenderState(_renderState);

        connect(
            &appController,
            &AppController::startMatch,
            this,
            &GameController::startGame
        );
    }

    void GameController::handleLoadFinished() {
        _gameModel->start();
    }

    void GameController::handleResumeGame() {
        _gamePaused = false;
        emit hideOverlayRequested();
    }

    void GameController::handleForfeit() {
        _gamePaused = false;
        _gameModel->stop();
        _gameModel.reset();
        _gameNetworkClient->disconnect();
        _gameNetworkClient.reset();
    }

    void GameController::startGame(const std::string& host, unsigned int port) {
        _gameNetworkClient = std::make_unique<networking::NetworkClient>(host, port);
        _gameModel = std::make_unique<model::GameModel>(*_gameNetworkClient);
        _renderState->store(nullptr, std::memory_order::release);
        _gameModel->setRenderState(_renderState);
        auto assetsToStoreOnGPU = _gameModel->init();
        emit loadRenderItems(assetsToStoreOnGPU);
    }

    void GameController::handleKeyPressed(Qt::Key key) {
        if (!_gameModel) {
            return;
        }

        auto eventSender = _gameModel->getEventSender();


        //TODO: remove opponent
        switch (key) {
            case Qt::Key_A: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_A,
                    .pressed = true,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_D: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_D,
                    .pressed = true,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_W: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_W,
                    .pressed = true,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_S: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_S,
                    .pressed = true,
                    .fromOpponent = false
                });
                break;
            }


            case Qt::Key_Left: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_A,
                    .pressed = true,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Right: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_D,
                    .pressed = true,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Up: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_W,
                    .pressed = true,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Down: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_S,
                    .pressed = true,
                    .fromOpponent = true
                });
                break;
            }

            default: break;
        }
    }

    void GameController::handleKeyReleased(Qt::Key key) {
        if (!_gameModel) {
            return;
        }

        auto eventSender = _gameModel->getEventSender();

        switch (key) {
            case Qt::Key_A: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_A,
                    .pressed = false,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_D: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_D,
                    .pressed = false,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_W: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_W,
                    .pressed = false,
                    .fromOpponent = false
                });
                break;
            }
            case Qt::Key_S: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_S,
                    .pressed = false,
                    .fromOpponent = false
                });
                break;
            }

            case Qt::Key_Left: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_A,
                    .pressed = false,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Right: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_D,
                    .pressed = false,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Up: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_W,
                    .pressed = false,
                    .fromOpponent = true
                });
                break;
            }
            case Qt::Key_Down: {
                eventSender.post(model::events::KeyEvent{
                    .key = model::events::Key::KEY_S,
                    .pressed = false,
                    .fromOpponent = true
                });
                break;
            }

            case Qt::Key_Escape: {
                if (!_gamePaused) {
                    emit showOverlayRequested(views::OverlayId::Pause);
                }
                else {
                    emit hideOverlayRequested();
                }
                _gamePaused = !_gamePaused;
                break;
            }

            default: break;
        }
    }

    void GameController::handleMousePressed(Qt::MouseButton button,glm::vec2 mousePosition, glm::vec2 viewportSize) {
        if (!_gameModel) {
            return;
        }

        auto pixelToWorld = [&](const glm::vec2& pixel) {
            auto camera = _gameModel->getCamera();

            glm::vec2 ndc{
                2.0f * mousePosition.x / viewportSize.x - 1.0f,
                1.0f - 2.0f * mousePosition.y / viewportSize.y
            };

            glm::vec4 viewPosition = camera.getInvP() * glm::vec4(
                ndc.x,
                ndc.y,
                0.0f,
                1.0f
            );

            viewPosition /= viewPosition.w;
            glm::vec4 worldPosition = camera.getInvV() * viewPosition;
            worldPosition /= worldPosition.w;
            return glm::vec2(worldPosition);
        };

        auto eventSender = _gameModel->getEventSender();

        switch (button) {
            case Qt::LeftButton: {
                eventSender.post(model::events::MouseEvent{
                    .button = model::events::MouseButton::MOUSE_LEFT,
                    .point = pixelToWorld(mousePosition),
                    .fromOpponent = false
                });
                break;
            }

            default: break;
        }
    }

    void GameController::handleMouseReleased(Qt::MouseButton button, glm::vec2 position) {}

    void GameController::handleMouseMoved(glm::vec2 position) {}
}


