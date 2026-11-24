
#pragma once

#include <QWidget>

class QLabel;
class QFrame;

namespace client::views::overlays {

    class GameResultOverlay : public QWidget {
        Q_OBJECT

    public:
        explicit GameResultOverlay(QWidget* parent = nullptr);

        void setResult(bool won);

        signals:
            void exitToMainMenuRequested();

    private:
        QLabel* _resultTitle = nullptr;
        QLabel* _resultSubtitle = nullptr;
    };

}
