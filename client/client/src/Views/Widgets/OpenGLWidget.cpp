#include "Views/Widgets/OpenGLWidget.h"
#include "Rendering/OpenGLRenderer.h"
#include "Rendering/Utility/OpenGLContextGuard.h"
#include "Repositories/ThreadSafeDataRepository.h"
#include <QTimer>



namespace client::views::widgets {


    OpenGLWidget::OpenGLWidget(QWidget* parent) : QOpenGLWidget(parent) {
        setFocusPolicy(Qt::StrongFocus);
        setMouseTracking(true);

        _renderTimer = new QTimer(this);
        _renderTimer->setTimerType(Qt::PreciseTimer);

        connect(
            _renderTimer,
            &QTimer::timeout,
            this,
            QOverload<>::of(&QOpenGLWidget::update)
        );

        _renderTimer->start(1000 / 120);
    }

    OpenGLWidget::~OpenGLWidget() {
        _renderTimer->stop();

        if (!_renderer || !isValid())
            return;

        rendering::utility::OpenGLContextGuard contextGuard(*this);

        _renderer->clearAssets();
        _renderer->deleteGpuPrograms();
        _renderer.reset();
    }

    void OpenGLWidget::loadRenderItems(
        const std::vector<
            std::variant<dto::GeometryDTO, dto::TextureDTO>
        >& dtos
    ) {
        if (!_renderer || !isValid())
            return;

        auto& textureRepository =
            core::ThreadSafeRepository<
                uint64_t,
                rendering::handles::TextureHandle
            >::instance();

        auto& geometryRepository =
            core::ThreadSafeRepository<
                uint64_t,
                rendering::handles::GeometryHandle
            >::instance();

        {
            rendering::utility::OpenGLContextGuard contextGuard(*this);

            for (const auto& dto : dtos) {
                std::visit(
                    [this, &geometryRepository, &textureRepository](
                        const auto& item
                    ) {
                        using T = std::decay_t<decltype(item)>;

                        if constexpr (
                            std::is_same_v<T, dto::GeometryDTO>
                        ) {
                            if (!geometryRepository.contains(item.id)) {
                                auto handle = _renderer->loadGeometry(item);

                                geometryRepository.insert(
                                    item.id,
                                    handle
                                );
                            }
                        }
                        else if constexpr (
                            std::is_same_v<T, dto::TextureDTO>
                        ) {
                            if (!textureRepository.contains(item.id)) {
                                auto handle = _renderer->loadTexture(item);

                                textureRepository.insert(
                                    item.id,
                                    handle
                                );
                            }
                        }
                    },
                    dto
                );
            }
        }

        update();

        emit loadingFinished();
    }


    // void OpenGLWidget::loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos) {
    //     if (!_renderer || !isValid()) {
    //         //TODO: Ez lehet hiba pont, ha később inicializál a opengl a játék indulásnál, gyakorlatilag ez lehetetlen.
    //         return;
    //     }
    //
    //
    //
    //     auto& textureRepository = core::ThreadSafeRepository<uint64_t, rendering::handles::TextureHandle>::instance();
    //     auto& geometryRepository = core::ThreadSafeRepository<uint64_t, rendering::handles::GeometryHandle>::instance();
    //
    //     for (const auto& dto : dtos) {
    //         std::visit([this, &geometryRepository, &textureRepository](const auto& item) {
    //             using T = std::decay_t<decltype(item)>;
    //
    //             if constexpr (std::is_same_v<T, dto::GeometryDTO>) {
    //                 if (!geometryRepository.contains(item.id)) {
    //                     auto handle = _renderer->loadGeometry(item);
    //                     geometryRepository.insert(item.id, handle);
    //                 }
    //             }
    //             else if constexpr (std::is_same_v<T, dto::TextureDTO>) {
    //                 if (!textureRepository.contains(item.id)) {
    //                     auto handle = _renderer->loadTexture(item);
    //                     textureRepository.insert(item.id, handle);
    //                 }
    //             }
    //         }, dto);
    //     }
    //
    //     update();
    //     emit loadingFinished();
    // }


    void OpenGLWidget::setRenderState(std::shared_ptr<dto::RenderState> renderState) {
        _renderState = std::move(renderState);
    }

    void OpenGLWidget::setGameEventsEnabled(bool enabled) {
        _gameEventsEnabled = enabled;
    }

    void OpenGLWidget::clearAssets() {
        if (!_renderer || !isValid())
            return;

        rendering::utility::OpenGLContextGuard contextGuard(*this);

        _renderer->clearAssets();
    }

    void OpenGLWidget::initializeGL() {
        _renderer = std::make_unique<rendering::OpenGLRenderer>();
        _renderer->initialize();
        _renderer->createGpuPrograms();
        emit rendererInitialized();
    }

    void OpenGLWidget::resizeGL(int width, int height) {
        if (_renderer) {
            _renderer->resize(width, height);
        }
    }

    void OpenGLWidget::paintGL() {
        if (!_renderer || !_renderState)
            return;

        auto state = _renderState->load(
            std::memory_order_acquire
        );

        if (!state)
            return;

        if (_gameEventsEnabled) {
            emit updateHud(
                state->playerHealth,
                state->playerMaxHealth,
                state->opponentHealth,
                state->opponentMaxHealth,
                state->remainingSecond
            );

            if (state->finished)
                emit gameFinished(state->won);
        }

        _renderer->render(state);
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
            glm::vec2(event->position().x(), event->position().y()),
            glm::vec2(width(), height())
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
