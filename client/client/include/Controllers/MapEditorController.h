#pragma once

#include <QObject>
#include <QSize>
#include <QString>
#include <glm/glm.hpp>

#include <memory>
#include <vector>
#include <variant>
#include <cstdint>
#include <string>

#include "Model/Camera/Camera.h"
#include "DTO/RenderStateDTO.h"
#include "DTO/GeometryDTO.h"
#include "DTO/TextureDTO.h"
#include "Repositories/HttpRepository.h"

namespace client::window {
    class MainWindow;
}

namespace client::model::entities::components {
    class RenderableComponentFactory;
}

namespace client::controllers {

    class MapEditorController final : public QObject {
        Q_OBJECT

    public:
        explicit MapEditorController(
            window::MainWindow* window,
            QObject* parent = nullptr
        );

        ~MapEditorController() override;

        [[nodiscard]] const std::vector<glm::vec2>&
            getPoints() const;

    signals:
        void backToMainMenu();

        void loadRenderItems(
            const std::vector<
                std::variant<dto::GeometryDTO, dto::TextureDTO>
            >& dtos
        );

    public slots:
        void startMapEditor();
        void handleLoadFinished();

        void handleMousePressed(
            Qt::MouseButton button,
            glm::vec2 position,
            glm::vec2 viewportSize
        );

        void handleResolutionChanged(const QSize& resolution);
        void handleSaveRequested(const QString& name);
        void handleCancelRequested();

    private:
        void preloadRenderItems();
        void regenerateTerrain();
        void updateRenderState();

        [[nodiscard]] glm::vec2 screenToWorld(
            const glm::vec2& position,
            const glm::vec2& viewportSize
        ) const;

        [[nodiscard]] dto::TextureDTO loadTextureFromResource(
            uint64_t id,
            const std::string& path,
            bool repeat
        );

        window::MainWindow* _window;

        model::camera::Camera _camera;

        std::unique_ptr<
            model::entities::components::RenderableComponentFactory
        > _renderableFactory;

        std::vector<glm::vec2> _points;

        std::shared_ptr<dto::RenderState> _renderState;

        uint64_t _backgroundGeometryId = 0;
        uint64_t _backgroundTextureId = 0;

        uint64_t _terrainGeometryId = 0;
        uint64_t _terrainTextureId = 0;

        uint64_t _nextItemId = uint64_t{1} << 63;

        bool _active = false;
        bool _assetsReady = false;

        repositories::HttpRepository _httpRepository;
    };
}