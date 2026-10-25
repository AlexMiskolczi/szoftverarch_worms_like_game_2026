#pragma once
#include "Views/ViewTypes.h"
#include <QObject>
#include <QString>

namespace client::window {
    class MainWindow;
}

namespace client::controllers {
    class AppController final : public QObject {
        Q_OBJECT
    public:
        explicit AppController(window::MainWindow* window, QObject* parent = nullptr);
        bool isLoggedIn() const { return !username_.isEmpty(); }
        QString currentUsername() const { return username_; }

    signals:
        void navigateRequested(views::ViewId target);
        void loginError(const QString& errorMsg);
        void loginSuccess();

    public slots:
        void login(QString username, QString password);
        void startGame();
        void logout();
        void backToMainMenu();

    private:
        window::MainWindow* window_;
        QString username_;
    };
}