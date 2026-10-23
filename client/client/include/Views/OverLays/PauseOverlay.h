#pragma once

#include <QWidget>

namespace client::views::overlays {

    class PauseOverlay final : public QWidget {
        Q_OBJECT

    public:
        explicit PauseOverlay(QWidget* parent = nullptr);

    signals:
        void resumeRequested();
        void forfeit();
    };

}