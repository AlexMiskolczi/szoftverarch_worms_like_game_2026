#pragma once

#include <QOpenGLWidget>
#include <QKeyEvent>
#include <QMouseEvent>
#include <glm/glm.hpp>
#include <memory>

#include "DTO/GeometryDTO.h"
#include "DTO/RenderStateDTO.h"
#include "DTO/TextureDTO.h"

namespace client::rendering {
    class OpenGLRenderer;
}

namespace client::views::widgets {

    class OpenGLWidget final : public QOpenGLWidget {
        Q_OBJECT

    public:
        explicit OpenGLWidget(QWidget* parent = nullptr);
        ~OpenGLWidget() override;

        void loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos);
        void setRenderState(std::shared_ptr<dto::RenderState> renderState);
        void setGameEventsEnabled(bool enabled);

    signals:
        void rendererInitialized();
        void keyPressed(Qt::Key key);
        void keyReleased(Qt::Key key);
        void mousePressed(Qt::MouseButton button, glm::vec2 position, glm::vec2 viewportSize);
        void mouseReleased(Qt::MouseButton button,glm::vec2 position);
        void mouseMoved(glm::vec2 position);
        void loadingFinished();
        void updateHud(
            float playerHealth,
            float playerMaxHealth,
            float opponentHealth,
            float opponentMaxHealth,
            float remainingSecond
        );
        void gameFinished(bool won);

    public slots:
        void clearAssets();

    protected:
        void initializeGL() override;
        void resizeGL(int width, int height) override;
        void paintGL() override;

        void keyPressEvent(QKeyEvent* event) override;
        void keyReleaseEvent(QKeyEvent* event) override;

        void mousePressEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;

    private:
        bool _gameEventsEnabled = true;
        QTimer* _renderTimer = nullptr;
        std::unique_ptr<rendering::OpenGLRenderer> _renderer;
        std::shared_ptr<dto::RenderState> _renderState = nullptr;
    };

}