#include "Controllers/AppController.h"
#include "Window/MainWindow.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"
#include <QtConcurrent/QtConcurrentRun>
#include <QFutureWatcher>

namespace client::controllers {
    AppController::AppController(window::MainWindow* window, MapEditorController& editorCont, QObject* parent):
    QObject(parent), window_(window), _httpRepository("127.0.0.1", 5000), _editorCont(editorCont) {
        //Login view login reuestet kiszolgálja a kontroller.
        connect(
            window_->loginView(), 
            &views::LoginView::loginRequested,
            this, 
            &AppController::login
        );

        connect(
            window_->loginView(),
            &views::LoginView::registerRequested,
            this,
            &AppController::reg
        );

        //Kontroller értesíti a view-t a változásról.
        connect(
            this,
            &AppController::loginSuccess,
            window_->loginView(),
            &views::LoginView::clearForm
        );

        connect(
            this,
            &AppController::loginViewErrorMessage,
            window_->loginView(),
            &views::LoginView::showMessage
        );

        connect(
            this,
            &AppController::loginViewSuccessMessage,
            window_->loginView(),
            &views::LoginView::showMessage
        );

        //KOntroller képes navigáziót kérni a main windovtól.
        connect(
            this, 
            &AppController::navigateRequested,
            window_, 
            &window::MainWindow::navigateTo
        );

        //Kontroller navigáció kilépéshez.
        connect(
            window_->mainMenuView(),
            &views::MainMenuView::logout,
            this,
            &AppController::logout
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::startGame,
            this,
            &AppController::startGame
        );

        //Navigáció feladásnál
        connect(
            window_->openGLView(),
            &views::OpenGLView::forfeit,
            this,
            &AppController::backToMainMenu
        );

        //Naavigáció meccs végén
        connect(
            window_->openGLView(),
            &views::OpenGLView::exitToMain,
            this,
            &AppController::backToMainMenu
        );

        //Match setup

        connect(
            window_->matchSetupView(),
            &views::MatchSetupView::cancelRequested,
            this,
            &AppController::backToMainMenu
        );

        connect(
            this,
            &AppController::setListItemsMatchSetup,
            window_->matchSetupView(),
            &views::MatchSetupView::setListItems
        );

        connect(
            this,
            &AppController::setDropdownItemsMatchSetup,
            window_->matchSetupView(),
            &views::MatchSetupView::setDropdownItems
        );

        connect(
            window_->matchSetupView(),
            &views::MatchSetupView::sendRequested,
            this,
            [this] (
                int opponentUserId,
                const QString& selectedMap,
                int turnLength,
                int weaponCount
            ) {
                auto* watcher = new QFutureWatcher<repositories::HttpRepository::Result>(window_->matchSetupView());

                connect(
                    watcher,
                    &QFutureWatcher<repositories::HttpRepository::Result>::finished,
                    this,
                    [this, watcher, selectedMap, turnLength, weaponCount] () {
                        const auto result = watcher->result();
                        watcher->deleteLater();

                        if (result.success) {
                            window_->matchSetupView()->completeSend(true, "Opponent accepted the request!");
                            auto hostPort = std::get<std::pair<std::string, unsigned int>>(result.data.value());
                            emit startMatch(hostPort.first, hostPort.second, selectedMap.toStdString(), static_cast<float>(turnLength), weaponCount);
                        }
                        else {
                            window_->matchSetupView()->completeSend(false, "Opponent rejected the request!");
                        }
                    }
                );

                auto future = QtConcurrent::run(
                    [this, opponentUserId, selectedMap, turnLength, weaponCount]() -> repositories::HttpRepository::Result {
                        return _httpRepository.ChallengeOpponent(
                            _userId,
                            opponentUserId,
                            selectedMap.toStdString(),
                            turnLength,
                            weaponCount
                        );
                    }
                );

                watcher->setFuture(future);
            }
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::challengeRefreshRequested,
            this,
            [this]() {
                auto challengesForUser = _httpRepository.getChallenges(_userId);
                if (challengesForUser.success)
                    window_->mainMenuView()->setChallenges(
                        std::get<std::vector<dto::ChallengeDTO>>(challengesForUser.data.value())
                    );
            }
        );

        connect(
            this,
            &AppController::challengeViewErrorMessage,
            window_->mainMenuView(),
            &views::MainMenuView::showMessage
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::rejectChallenge,
            this,
            [this](const std::string challengeId) {
                auto result = _httpRepository.rejectChallenge(challengeId, _userId);
                if (!result.success) {
                    emit challengeViewErrorMessage("Failed to reject challenge!");
                }
                auto challengesForUser = _httpRepository.getChallenges(_userId);
                if (challengesForUser.success)
                    window_->mainMenuView()->setChallenges(
                        std::get<std::vector<dto::ChallengeDTO>>(challengesForUser.data.value())
                    );
            }
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::acceptChallenge,
            this,
            [this](const std::string& challengeId, const std::string& mapid, int turnDuration, int weaponCount) {
                auto result = _httpRepository.acceptChallenge(challengeId, _userId);
                if (!result.success) {
                    emit challengeViewErrorMessage("Failed to accept challenge!");
                }
                auto hostPort = std::get<std::pair<std::string, unsigned int>>(result.data.value());
                emit startMatch(hostPort.first, hostPort.second, mapid, static_cast<float>(turnDuration), weaponCount);
            }
        );

        connect(
            this,
            &AppController::startMatch,
            this,
            [this](const std::string& host, unsigned int port) {
                emit navigateRequested(views::ViewId::Game);
            }
        );

        connect(
            window_->mainMenuView(),
            &views::MainMenuView::mapEditorRequested,
            this,
            [this] {
                emit navigateRequested(views::ViewId::MapEditor);
                _editorCont.startMapEditor();
            }
        );

        connect(
            &_editorCont,
            &MapEditorController::backToMainMenu,
            this,
            &AppController::backToMainMenu
        );

    }

    void AppController::login(QString username, QString password) {
        if (username.trimmed().isEmpty() || password.isEmpty()) {
            emit loginViewErrorMessage("Input a valid username and password!");
            return;
        }
        auto result = _httpRepository.login(username.trimmed().toStdString(),password.trimmed().toStdString());
        if (!result.success) {
            emit loginViewErrorMessage("Login failed, wrong password or username!");
            return;
        }
        username_ = username.trimmed();
        _userId = std::get<int32_t>(result.data.value());
        emit loginSuccess();
        emit navigateRequested(views::ViewId::MainMenu);
    }

    void AppController::reg(QString username, QString password) {
        if (username.trimmed().isEmpty() || password.isEmpty()) {
            emit loginViewErrorMessage("Input a valid username and password!");
            return;
        }
        auto result = _httpRepository.registerNewUser(username.trimmed().toStdString(),password.trimmed().toStdString());
        if (result.success) {
            emit loginViewSuccessMessage("Successful registration, you can login now!");
            return;
        }
        std::string message = std::string("Failed to register! (")+ result.error + ")";
        emit loginViewErrorMessage(message.c_str());
    }

    void AppController::startGame() {
        auto userResults = _httpRepository.getUsers(_userId);
        auto mapResults = _httpRepository.getMaps();

        if (mapResults.success && userResults.success) {
            emit setListItemsMatchSetup(std::get<std::vector<std::pair<int32_t, std::string>>>(userResults.data.value()));
            emit setDropdownItemsMatchSetup(std::get<std::vector<std::string>>(mapResults.data.value()));
            emit navigateRequested(views::ViewId::MatchSetup);
        }
    }

    void AppController::logout() {
        username_.clear();
        emit navigateRequested(views::ViewId::Login);
    }


    void AppController::backToMainMenu() {
        emit navigateRequested(views::ViewId::MainMenu);
    }
}


