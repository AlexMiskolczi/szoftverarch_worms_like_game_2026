#include "Controllers/MapEditorController.h"

#include "Window/MainWindow.h"
#include "Views/MapEditorView.h"
#include "Model/GameModel.h"
#include "Model/Alg/Chaikin.h"

#include <glm/gtc/matrix_transform.hpp>

#include <QImage>

#include <atomic>
#include <cstring>
#include <utility>
#include <stdexcept>

namespace client::controllers {

    MapEditorController::MapEditorController(
        window::MainWindow* window,
        QObject* parent
    )
        : QObject(parent),
          _window(window),
          _camera(30.0f, 30.0f),
          _renderableFactory(std::make_unique<
              model::entities::components::RenderableComponentFactory
          >()),
          _renderState(std::make_shared<dto::RenderState>()),
          _httpRepository("127.0.0.1", 5000){

        connect(
            _window->mapEditorView(),
            &views::MapEditorView::mousePressed,
            this,
            &MapEditorController::handleMousePressed
        );

        connect(
            _window->mapEditorView(),
            &views::MapEditorView::resolutionChanged,
            this,
            &MapEditorController::handleResolutionChanged
        );

        connect(
            _window->mapEditorView(),
            &views::MapEditorView::saveRequested,
            this,
            &MapEditorController::handleSaveRequested
        );

        connect(
            _window->mapEditorView(),
            &views::MapEditorView::cancelRequested,
            this,
            &MapEditorController::handleCancelRequested
        );

        connect(
            this,
            &MapEditorController::loadRenderItems,
            _window->mapEditorView(),
            &views::MapEditorView::loadRenderItems
        );

        connect(
            _window->mapEditorView(),
            &views::MapEditorView::loadingFinished,
            this,
            &MapEditorController::handleLoadFinished
        );

        _renderState->store(
            nullptr,
            std::memory_order_release
        );

        _window->mapEditorView()->setRenderState(
            _renderState
        );
    }

    MapEditorController::~MapEditorController() = default;


    void MapEditorController::startMapEditor() {
        _active = true;
        _assetsReady = false;

        _points.clear();
        _terrainGeometryId = 0;

        const auto resolution =
            _window->mapEditorView()->getResolution();

        _camera = model::camera::Camera(
            static_cast<float>(resolution.width()),
            static_cast<float>(resolution.height())
        );

        _renderState->store(
            nullptr,
            std::memory_order_release
        );

        preloadRenderItems();
    }


    void MapEditorController::preloadRenderItems() {
        std::vector<
            std::variant<dto::GeometryDTO, dto::TextureDTO>
        > dtos;

        auto backgroundTexture = loadTextureFromResource(
            ++_nextItemId,
            ":/images/background.png",
            false
        );

        auto terrainTexture = loadTextureFromResource(
            ++_nextItemId,
            ":/images/terain.png",
            true
        );

        auto backgroundGeometry =
            _renderableFactory->makeTexturedSquare();

        backgroundGeometry.id = ++_nextItemId;

        _backgroundTextureId = backgroundTexture.id;
        _terrainTextureId = terrainTexture.id;
        _backgroundGeometryId = backgroundGeometry.id;

        dtos.emplace_back(std::move(backgroundTexture));
        dtos.emplace_back(std::move(terrainTexture));
        dtos.emplace_back(std::move(backgroundGeometry));

        emit loadRenderItems(dtos);
    }


    void MapEditorController::handleLoadFinished() {
        if (!_active)
            return;

        _assetsReady = true;

        updateRenderState();
    }


    void MapEditorController::handleMousePressed(
        Qt::MouseButton button,
        glm::vec2 position,
        glm::vec2 viewportSize
    ) {
        if (!_active || !_assetsReady)
            return;

        switch (button) {
            case Qt::LeftButton: {
                if (viewportSize.x <= 0.0f ||
                    viewportSize.y <= 0.0f) {
                    return;
                }

                const auto point = screenToWorld(
                    position,
                    viewportSize
                );

                if (!_points.empty() &&
                    point.x <= _points.back().x) {
                    return;
                }

                _points.push_back(point);

                break;
            }

            case Qt::RightButton: {
                if (_points.empty())
                    return;

                _points.pop_back();

                break;
            }

            default:
                return;
        }

        regenerateTerrain();
    }


    void MapEditorController::regenerateTerrain() {
        if (_points.size() < 2) {
            _terrainGeometryId = 0;

            updateRenderState();

            return;
        }

        const auto resolution =
            _window->mapEditorView()->getResolution();

        const glm::vec2 halfSize{
            resolution.width() / 2.0f,
            resolution.height() / 2.0f
        };

        std::vector<glm::vec2> localPoints;
        localPoints.reserve(_points.size());

        for (const auto& point : _points) {
            localPoints.push_back(point + halfSize);
        }

        const auto terrainPoints =
            model::alg::chaikin::chaikinSmooth(
                localPoints,
                3
            );

        auto terrainGeometry =
            _renderableFactory->makeTexturedSpline(
                terrainPoints,
                0.0f
            );

        terrainGeometry.id = ++_nextItemId;

        _terrainGeometryId = terrainGeometry.id;

        std::vector<
            std::variant<dto::GeometryDTO, dto::TextureDTO>
        > dtos;

        dtos.emplace_back(std::move(terrainGeometry));

        _assetsReady = false;

        emit loadRenderItems(dtos);
    }


    void MapEditorController::handleResolutionChanged(
        const QSize& resolution
    ) {
        _camera = model::camera::Camera(
            static_cast<float>(resolution.width()),
            static_cast<float>(resolution.height())
        );

        if (!_active || !_assetsReady)
            return;

        regenerateTerrain();
    }


    glm::vec2 MapEditorController::screenToWorld(
        const glm::vec2& position,
        const glm::vec2& viewportSize
    ) const {
        const glm::vec4 ndc{
            2.0f * position.x / viewportSize.x - 1.0f,
            1.0f - 2.0f * position.y / viewportSize.y,
            0.0f,
            1.0f
        };

        const glm::vec4 worldPosition =
            _camera.getInvV() *
            _camera.getInvP() *
            ndc;

        return glm::vec2(worldPosition) / worldPosition.w;
    }


    void MapEditorController::updateRenderState() {
        if (!_active || !_assetsReady)
            return;

        auto state = std::make_shared<dto::RenderStateDTO>();

        state->projection = _camera.getP();
        state->view = _camera.getV();

        const auto resolution =
            _window->mapEditorView()->getResolution();

        const float width =
            static_cast<float>(resolution.width());

        const float height =
            static_cast<float>(resolution.height());

        // Background

        state->background = dto::StaticRenderInstanceDTO{
            .geometryId = _backgroundGeometryId,
            .textureId = _backgroundTextureId,
            .transform = glm::scale(
                glm::mat4(1.0f),
                glm::vec3(width, height, 1.0f)
            )
        };

        // Terrain

        if (_terrainGeometryId != 0) {
            state->map = dto::StaticRenderInstanceDTO{
                .geometryId = _terrainGeometryId,
                .textureId = _terrainTextureId,
                .transform = glm::translate(
                    glm::mat4(1.0f),
                    glm::vec3(
                        -width / 2.0f,
                        -height / 2.0f,
                        0.0f
                    )
                )
            };
        }
        else {
            // Invisible placeholder until terrain is available.
            state->map = dto::StaticRenderInstanceDTO{
                .geometryId = _backgroundGeometryId,
                .textureId = _terrainTextureId,
                .transform = glm::scale(
                    glm::mat4(1.0f),
                    glm::vec3(0.0f, 0.0f, 1.0f)
                )
            };
        }

        // Control points

        state->entities.reserve(_points.size());

        for (const auto& point : _points) {
            auto transform = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(point, 0.0f)
            );

            transform = glm::scale(
                transform,
                glm::vec3(0.25f, 0.25f, 1.0f)
            );

            state->entities.push_back(
                dto::StaticRenderInstanceDTO{
                    .geometryId = _backgroundGeometryId,
                    .textureId = _terrainTextureId,
                    .transform = transform
                }
            );
        }

        state->finished = false;
        state->won = false;

        _renderState->store(
            std::move(state),
            std::memory_order_release
        );
    }


    void MapEditorController::handleSaveRequested(
    const QString& name
) {
        if (!_active || !_assetsReady || _points.size() < 2)
            return;

        const auto resolution =
            _window->mapEditorView()->getResolution();

        const glm::vec2 halfSize{
            resolution.width() / 2.0f,
            resolution.height() / 2.0f
        };

        constexpr float offscreenOffset = 5.0f;

        std::vector<glm::vec2> localPoints;
        localPoints.reserve(_points.size() + 2);

        // Left offscreen point
        localPoints.emplace_back(
            -offscreenOffset,
            _points.front().y + halfSize.y
        );

        // Control points
        for (const auto& point : _points) {
            localPoints.push_back(point + halfSize);
        }

        // Right offscreen point
        localPoints.emplace_back(
            static_cast<float>(resolution.width()) + offscreenOffset,
            _points.back().y + halfSize.y
        );

        _httpRepository.SaveMap(
            name.toStdString(),
            resolution.width(),
            resolution.height(),
            localPoints
        );

        handleCancelRequested();
    }


    void MapEditorController::handleCancelRequested() {
        _active = false;
        _assetsReady = false;

        _points.clear();
        _terrainGeometryId = 0;

        _renderState->store(
            nullptr,
            std::memory_order_release
        );

        emit backToMainMenu();
    }


    const std::vector<glm::vec2>&
    MapEditorController::getPoints() const {
        return _points;
    }


    dto::TextureDTO MapEditorController::loadTextureFromResource(
        uint64_t id,
        const std::string& path,
        bool repeat
    ) {
        QImage image(path.c_str());

        if (image.isNull()) {
            throw std::runtime_error(
                "Failed to load texture: " + path
            );
        }

        image = image.convertToFormat(
            QImage::Format_RGBA8888
        );

        image = image.flipped();

        dto::TextureDTO result;

        result.id = id;
        result.width = image.width();
        result.height = image.height();
        result.format = dto::TextureFormat::RGBA;
        result.repeat = repeat;

        const size_t rowBytes =
            static_cast<size_t>(result.width) * 4;

        result.data.resize(
            rowBytes * static_cast<size_t>(result.height)
        );

        for (int y = 0; y < result.height; ++y) {
            std::memcpy(
                result.data.data() + y * rowBytes,
                image.constScanLine(y),
                rowBytes
            );
        }

        return result;
    }
}