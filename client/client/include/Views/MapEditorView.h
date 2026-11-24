#pragma once

#include <QWidget>
#include <QSize>
#include <QString>

#include "BaseView.h"
#include "Views/Widgets/OpenGLWidget.h"

class QComboBox;
class QLineEdit;
class QPushButton;

namespace client::views {

    class MapEditorView final : public BaseView {
        Q_OBJECT

    public:
        explicit MapEditorView(QWidget* parent = nullptr);
        ~MapEditorView() override = default;

        ViewId viewId() const override {
            return ViewId::MapEditor;
        }

        [[nodiscard]] QSize getResolution() const;
        [[nodiscard]] QString getMapName() const;

        void setRenderState(
            std::shared_ptr<dto::RenderState> renderState
        );

        signals:
            void mousePressed(
                Qt::MouseButton button,
                glm::vec2 position,
                glm::vec2 viewportSize
            );

        void loadingFinished();
        void resolutionChanged(const QSize& resolution);
        void saveRequested(const QString& name);
        void cancelRequested();

    public slots:
        void loadRenderItems(
            const std::vector<
                std::variant<dto::GeometryDTO, dto::TextureDTO>
            >& dtos
        );

    private:
        QComboBox* _resolutionComboBox;
        QLineEdit* _mapNameEdit;
        QPushButton* _saveButton;
        QPushButton* _cancelButton;

        widgets::OpenGLWidget* _openGLWidget;
    };
}