#include "Controllers/AppController.h"
#include "Window/MainWindow.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"


namespace client::controllers {
    AppController::AppController(window::MainWindow* window, QObject* parent): QObject(parent), window_(window) {
        //Login view login reuestet kiszolgálja a kontroller.
        connect(
            window_->loginView(), 
            &views::LoginView::loginRequested,
            this, 
            &AppController::login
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
            &AppController::loginError,
            window_->loginView(),
            &views::LoginView::showError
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

        // navigáció játék indításhoz.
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
    }

    void AppController::login(QString username, QString password) {
        if (username.trimmed().isEmpty() || password.isEmpty()) {
            emit loginError("Input a valid username and password!");
            return;
        }
        username_ = username.trimmed();
        emit loginSuccess();
        emit navigateRequested(views::ViewId::MainMenu);
    }

    void AppController::startGame() {
        emit navigateRequested(views::ViewId::Game);
    }

    void AppController::logout() {
        username_.clear();
        emit navigateRequested(views::ViewId::Login);
    }


    void AppController::backToMainMenu() {
        emit navigateRequested(views::ViewId::MainMenu);
    }
}


