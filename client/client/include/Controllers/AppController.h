#pragma once
#include "Views/ViewTypes.h"
#include <QObject>
#include <QString>

#include "MapEditorController.h"
#include "Repositories/HttpRepository.h"
#include "QColor"

namespace client::window {
    class MainWindow;
}

namespace client::controllers {

    class AppController final : public QObject {
        Q_OBJECT
    public:
        explicit AppController(window::MainWindow* window, MapEditorController& editorCont, QObject* parent = nullptr);
        bool isLoggedIn() const { return !username_.isEmpty(); }
        QString currentUsername() const { return username_; }
        uint32_t getUserId() const { return _userId; }


    signals:
        void navigateRequested(views::ViewId target);
        void loginViewErrorMessage(const QString& errorMsg, const QColor& color = QColor(Qt::red));
        void loginViewSuccessMessage(const QString& errorMsg, const QColor& color = QColor(Qt::green));
        void challengeViewErrorMessage(const QString& errorMsg, const QColor& color = QColor(Qt::red));
        void loginSuccess();
        void setListItemsMatchSetup(const std::vector<std::pair<int32_t, std::string>>& items);
        void setDropdownItemsMatchSetup(const std::vector<std::string>& items);
        void startMatch(const std::string& host, unsigned int port, const std::string& mapId, float roundDuration, int weaponCount);

    public slots:
        void login(QString username, QString password);
        void reg(QString username, QString password);
        void startGame();
        void logout();
        void backToMainMenu();


    private:
        window::MainWindow* window_;
        QString username_;
        int32_t _userId;
        repositories::HttpRepository _httpRepository;
        MapEditorController& _editorCont;
    };
}