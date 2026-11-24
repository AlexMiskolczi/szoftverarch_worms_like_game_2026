#pragma once
#include "Views/ViewTypes.h"
#include <QObject>
#include <QString>
#include <glm/glm.hpp>
#include "Model/GameModel.h"
#include "eNetArch/NetworkClient.h"


namespace client::window {
    class MainWindow;
}

namespace client::controllers {
    class AppController;

    class GameController final : public QObject {
        Q_OBJECT
    public:
        explicit GameController(window::MainWindow* window, AppController& appController, QObject* parent = nullptr);

    signals:
        void showOverlayRequested(views::OverlayId overlay);
        void hideOverlayRequested();
        void loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos);
        void navigateRequested(views::ViewId target);
        void clearAssets();

    public slots:
        void handleLoadFinished();
        void handleResumeGame();
        void handleForfeit();
        void handleGameEnd();
        void startGame(const std::string& host, unsigned int port, const std::string& mapId, float roundDuration, int weaponCount);
        void handleKeyPressed(Qt::Key key);
        void handleKeyReleased(Qt::Key key);
        void characterSelected(
            uint32_t characterId,
            float speed,
            float jumpSpeed,
            float health
        );


        void handleMousePressed(
            Qt::MouseButton button,
            glm::vec2 position,
            glm::vec2 viewportSize
        );

        void handleMouseReleased(
            Qt::MouseButton button,
            glm::vec2 position
        );

        void handleMouseMoved(glm::vec2 position);

    private:
        bool _gamePaused = false;
        window::MainWindow* _window;
        std::unique_ptr<model::GameModel> _gameModel = nullptr;
        std::shared_ptr<dto::RenderState> _renderState = nullptr;
        std::unique_ptr<networking::NetworkClient> _gameNetworkClient = nullptr;
        AppController& _appController;
    };
}