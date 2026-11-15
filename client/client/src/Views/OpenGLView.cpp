#include "Views/OpenGLView.h"
#include "Views/Widgets/OpenGLWidget.h"
#include "Views/OverLays/PauseOverlay.h"

#include <QStackedLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QShortcut>


namespace client::views {

    OpenGLView::OpenGLView(QWidget* parent)
        : BaseView(parent)
    {
        _openGLWidget = new widgets::OpenGLWidget(this);

        _pauseOverlay = new overlays::PauseOverlay(this);

        auto* layout = new QStackedLayout(this);
        layout->setStackingMode(QStackedLayout::StackAll);
        layout->addWidget(_openGLWidget);
        layout->addWidget(_pauseOverlay);

        _pauseOverlay->hide();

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
                emit keyPressed(Qt::Key_Escape);
                emit keyReleased(Qt::Key_Escape);
            }
        );
    }

    void OpenGLView::setRenderState(std::shared_ptr<dto::RenderState> renderState) {
        _openGLWidget->setRenderState(std::move(renderState));
    }

    void OpenGLView::activate() {
        BaseView::activate();
        _openGLWidget->setFocus();
        _openGLWidget->update();
    }

    void OpenGLView::deactivate() {
        hideOverlay();
        BaseView::deactivate();
    }

    void OpenGLView::showOverlay(OverlayId overlay) {
        if (overlay == OverlayId::Pause) {
            _pauseOverlay->show();
            _pauseOverlay->raise();
            _pauseOverlay->setFocus();
        }
    }

    void OpenGLView::hideOverlay() {
        _pauseOverlay->hide();
        _openGLWidget->setFocus();
    }

    void OpenGLView::loadRenderItems(const std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>>& dtos) {
        _openGLWidget->loadRenderItems(dtos);
    }
}
