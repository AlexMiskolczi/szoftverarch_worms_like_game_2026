#include "Views/OpenGLView.h"
#include "Views/Widgets/OpenGLWidget.h"
#include "Views/OverLays/PauseOverlay.h"
#include "Views/OverLays/GameHudOverlay.h"
#include <QStackedLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QShortcut>
#include "Views/OverLays/GameResultOverlay.h"


namespace client::views {

    OpenGLView::OpenGLView(QWidget* parent)
        : BaseView(parent)
    {
        _openGLWidget = new widgets::OpenGLWidget(this);
        _hudOverlay = new overlays::GameHudOverlay(this);
        _pauseOverlay = new overlays::PauseOverlay(this);
        _gameResultOverlay = new overlays::GameResultOverlay(this);

        _stackLayout = new QStackedLayout(this);
        _stackLayout->setStackingMode(QStackedLayout::StackAll);
        _stackLayout->addWidget(_openGLWidget);
        _stackLayout->addWidget(_hudOverlay);
        _stackLayout->addWidget(_pauseOverlay);
        _stackLayout->addWidget(_gameResultOverlay);

        _gameResultOverlay->hide();
        _pauseOverlay->hide();

        _stackLayout->setCurrentWidget(_hudOverlay);

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::keyPressed,
            this,
            &OpenGLView::keyPressed
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::keyReleased,
            this,
            &OpenGLView::keyReleased
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::mousePressed,
            this,
            &OpenGLView::mousePressed
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::mouseReleased,
            this,
            &OpenGLView::mouseReleased
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::mouseMoved,
            this,
            &OpenGLView::mouseMoved
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::loadingFinished,
            this,
            &OpenGLView::loadingFinished
        );

        connect(
            _pauseOverlay,
            &overlays::PauseOverlay::resumeRequested,
            this,
            &OpenGLView::resumeGame
        );

        connect(
            _pauseOverlay,
            &overlays::PauseOverlay::forfeit,
            this,
            &OpenGLView::forfeit
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::updateHud,
            this,
            &OpenGLView::updateHud
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::gameFinished,
            this,
            &OpenGLView::showGameResult
        );

        connect(
            _gameResultOverlay,
            &overlays::GameResultOverlay::exitToMainMenuRequested,
            this,
            &OpenGLView::exitToMain
        );

        auto* escapeShortcut = new QShortcut(
            QKeySequence(Qt::Key_Escape),
            this
        );

        escapeShortcut->setContext(Qt::WidgetWithChildrenShortcut);

        connect(
            escapeShortcut,
            &QShortcut::activated,
            this,
            [this]() {
                if (_gameFinished)
                    return;

                emit keyPressed(Qt::Key_Escape);
                emit keyReleased(Qt::Key_Escape);
            }
        );
    }

    void OpenGLView::setRenderState(std::shared_ptr<dto::RenderState> renderState) {
        _openGLWidget->setRenderState(std::move(renderState));
    }

    void OpenGLView::clearAssets() {
        _openGLWidget->clearAssets();
    }
    
    void OpenGLView::activate() {
        BaseView::activate();

        _gameFinished = false;
        _gameResultOverlay->hide();
        _pauseOverlay->hide();

        _stackLayout->setCurrentWidget(_hudOverlay);

        _openGLWidget->setFocus();
        _openGLWidget->update();
    }

    void OpenGLView::deactivate() {
        hideOverlay();
        BaseView::deactivate();
    }

    void OpenGLView::showOverlay(OverlayId overlay) {
        if (_gameFinished)
            return;

        if (overlay == OverlayId::Pause) {
            _pauseOverlay->show();
            _stackLayout->setCurrentWidget(_pauseOverlay);
            _pauseOverlay->raise();
            _pauseOverlay->setFocus();
        }
    }

    void OpenGLView::hideOverlay() {
        _pauseOverlay->hide();
        _stackLayout->setCurrentWidget(_hudOverlay);
        _openGLWidget->setFocus();
    }

    void OpenGLView::loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos) {
        _openGLWidget->loadRenderItems(dtos);
    }

    void OpenGLView::updateHud(float playerHealth, float playerMaxHealth, float opponentHealth, float opponentMaxHealth, float remainingSecond) {
        _hudOverlay->updateHud(playerHealth,playerMaxHealth,opponentHealth,opponentMaxHealth,remainingSecond);
    }

    void OpenGLView::showGameResult(bool won) {
        if (_gameFinished)
            return;

        _gameFinished = true;

        _pauseOverlay->hide();

        _gameResultOverlay->setResult(won);
        _gameResultOverlay->show();

        _stackLayout->setCurrentWidget(_gameResultOverlay);
        _gameResultOverlay->raise();
        _gameResultOverlay->setFocus();
    }
}
