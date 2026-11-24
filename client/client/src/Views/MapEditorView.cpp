#include "Views/MapEditorView.h"
#include "Rendering/Utility/OpenGLContextGuard.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QVariant>
#include <QSizePolicy>
#include <QFrame>
#include <QFile>

#include <utility>

namespace client::views {

    MapEditorView::MapEditorView(QWidget* parent)
        : BaseView(parent),
          _resolutionComboBox(new QComboBox(this)),
          _mapNameEdit(new QLineEdit(this)),
          _saveButton(new QPushButton("SAVE", this)),
          _cancelButton(new QPushButton("CANCEL", this)),
          _openGLWidget(new widgets::OpenGLWidget(this)) {

        setObjectName("mapEditorRoot");

        _resolutionComboBox->setObjectName("resolutionComboBox");
        _mapNameEdit->setObjectName("mapNameEdit");
        _saveButton->setObjectName("saveButton");
        _cancelButton->setObjectName("cancelButton");

        _resolutionComboBox->addItem(
            "20 x 20", QSize(20, 20)
        );

        _resolutionComboBox->addItem(
            "30 x 30", QSize(30, 30)
        );

        _resolutionComboBox->addItem(
            "50 x 50", QSize(50, 50)
        );

        _resolutionComboBox->setCurrentIndex(1);
        _resolutionComboBox->setMinimumWidth(130);

        _mapNameEdit->setPlaceholderText("Map name...");
        _mapNameEdit->setMinimumWidth(180);

        _saveButton->setEnabled(false);
        _saveButton->setMinimumWidth(100);
        _cancelButton->setMinimumWidth(100);

        _openGLWidget->setCursor(Qt::CrossCursor);

        _openGLWidget->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        // Toolbar

        auto* toolbarPanel = new QFrame(this);
        toolbarPanel->setObjectName("mapEditorToolbar");

        auto* toolbarLayout = new QHBoxLayout(toolbarPanel);

        toolbarLayout->setContentsMargins(12, 8, 12, 8);
        toolbarLayout->setSpacing(10);

        auto* resolutionLabel = new QLabel(
            "Resolution:",
            toolbarPanel
        );

        resolutionLabel->setObjectName("fieldLabel");

        toolbarLayout->addWidget(resolutionLabel);
        toolbarLayout->addWidget(_resolutionComboBox);
        toolbarLayout->addStretch();
        toolbarLayout->addWidget(_mapNameEdit);
        toolbarLayout->addWidget(_saveButton);
        toolbarLayout->addWidget(_cancelButton);

        // OpenGL viewport

        auto* viewportFrame = new QFrame(this);
        viewportFrame->setObjectName("mapEditorViewport");

        auto* viewportLayout = new QVBoxLayout(viewportFrame);

        viewportLayout->setContentsMargins(2, 2, 2, 2);
        viewportLayout->setSpacing(0);
        viewportLayout->addWidget(_openGLWidget, 1);

        // Main layout

        auto* mainLayout = new QVBoxLayout(this);

        mainLayout->setContentsMargins(8, 8, 8, 8);
        mainLayout->setSpacing(8);

        mainLayout->addWidget(toolbarPanel);
        mainLayout->addWidget(viewportFrame, 1);

        // Stylesheet

        QFile styleFile(":/styles/map_editor.qss");

        if (styleFile.open(QIODevice::ReadOnly)) {
            setStyleSheet(
                QString::fromUtf8(styleFile.readAll())
            );
        }

        // Signals

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::mousePressed,
            this,
            &MapEditorView::mousePressed
        );

        connect(
            _resolutionComboBox,
            &QComboBox::currentIndexChanged,
            this,
            [this](int) {
                emit resolutionChanged(getResolution());
            }
        );

        connect(
            _mapNameEdit,
            &QLineEdit::textChanged,
            this,
            [this](const QString& text) {
                _saveButton->setEnabled(
                    !text.trimmed().isEmpty()
                );
            }
        );

        connect(
            _saveButton,
            &QPushButton::clicked,
            this,
            [this]() {
                emit saveRequested(getMapName());
            }
        );

        connect(
            _cancelButton,
            &QPushButton::clicked,
            this,
            &MapEditorView::cancelRequested
        );

        connect(
            _openGLWidget,
            &widgets::OpenGLWidget::loadingFinished,
            this,
            &MapEditorView::loadingFinished
        );
    }

    void MapEditorView::setRenderState(
        std::shared_ptr<dto::RenderState> renderState
    ) {
        _openGLWidget->setRenderState(
            std::move(renderState)
        );
    }

    void MapEditorView::loadRenderItems(
        const std::vector<
            std::variant<dto::GeometryDTO, dto::TextureDTO>
        >& dtos
    ) {
        if (!_openGLWidget->isValid()) {
            connect(
                _openGLWidget,
                &QOpenGLWidget::frameSwapped,
                this,
                [this, dtos]() {
                    loadRenderItems(dtos);
                },
                static_cast<Qt::ConnectionType>(
                    Qt::QueuedConnection |
                    Qt::SingleShotConnection
                )
            );

            return;
        }

        rendering::utility::OpenGLContextGuard guard(
            *_openGLWidget
        );

        _openGLWidget->loadRenderItems(dtos);
    }

    QSize MapEditorView::getResolution() const {
        return _resolutionComboBox->currentData().toSize();
    }

    QString MapEditorView::getMapName() const {
        return _mapNameEdit->text().trimmed();
    }
}