#pragma once

#include <QWidget>
#include <QString>
#include "Views/ViewTypes.h"

namespace client::views {

    class BaseView : public QWidget {
        Q_OBJECT

    public:
        explicit BaseView(QWidget* parent = nullptr);
        ~BaseView() override = default;

        [[nodiscard]] virtual ViewId viewId() const = 0;

    signals:
        void navigationRequested(const ViewId& viewId);
        void overlayCloseRequested();

    public slots:
        virtual void activate();
        virtual void deactivate();
        virtual void showOverlay(OverlayId overlay);
        virtual void hideOverlay();

        virtual void setInputEnabled(bool enabled);

    protected:
        bool _inputEnabled = true;
    };

}