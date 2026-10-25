#pragma once
#include "Views/BaseView.h"
#include <QString>
class QLineEdit;
class QLabel;

namespace client::views {
    class MainMenuView final : public BaseView {
        Q_OBJECT
    public:
        explicit MainMenuView(QWidget* parent = nullptr);
        ViewId viewId() const override { return ViewId::MainMenu;};

    signals:
        void startGame();
        void logout();
    };
}


