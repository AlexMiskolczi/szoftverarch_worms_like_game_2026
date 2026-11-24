#pragma once

#include "Views/BaseView.h"
#include <glm/glm.hpp>

#include "DTO/GeometryDTO.h"
#include "DTO/RenderStateDTO.h"
#include "DTO/TextureDTO.h"

#include <QStackedLayout>
#include <QString>

namespace client::views::overlays {
    class GameResultOverlay;
    class GameHudOverlay;
}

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

        void setRenderState(std::shared_ptr<dto::RenderState> renderState);

    signals:
        void forfeit();
        void exitToMain();
        void resumeGame();
        void keyPressed(Qt::Key key);
        void keyReleased(Qt::Key key);
        void mousePressed(Qt::MouseButton button, glm::vec2 position, glm::vec2 viewportSize);
        void mouseReleased(Qt::MouseButton button, glm::vec2 position);
        void mouseMoved(glm::vec2 position);
        void loadingFinished();

    public slots:
        void clearAssets();
        void activate() override;
        void deactivate() override;
        void showOverlay(OverlayId overlay) override;
        void hideOverlay() override;
        void loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos);
        void updateHud(
            float playerHealth,
            float playerMaxHealth,
            float opponentHealth,
            float opponentMaxHealth,
            float remainingSecond
        );
        void showGameResult(bool won);

    private:
        widgets::OpenGLWidget* _openGLWidget = nullptr;
        overlays::PauseOverlay* _pauseOverlay = nullptr;
        overlays::GameHudOverlay* _hudOverlay = nullptr;
        overlays::GameResultOverlay* _gameResultOverlay = nullptr;
        QStackedLayout* _stackLayout = nullptr;
        bool _gameFinished = false;
    };

}