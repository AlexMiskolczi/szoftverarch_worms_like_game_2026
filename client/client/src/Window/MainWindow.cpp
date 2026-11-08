#include "Window/MainWindow.h"

#include <qevent.h>

#include "Views/BaseView.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"
#include <QStackedWidget>


namespace client::window {
    MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
        _pages = new QStackedWidget(this);
        _login = new views::LoginView(_pages);
        _openGL = new views::OpenGLView(_pages);
        _mainMenu = new views::MainMenuView(_pages);
        _pages->addWidget(_login);
        _pages->addWidget(_openGL);
        _pages->addWidget(_mainMenu);
        setCentralWidget(_pages);
        resize(1280, 720);
        navigateTo(views::ViewId::Login);
    }

    views::LoginView* MainWindow::loginView() const {
        return _login;
    }

    views::OpenGLView* MainWindow::openGLView() const {
        return _openGL;
    }

    views::MainMenuView* MainWindow::mainMenuView() const {
        return _mainMenu;
    }

    void MainWindow::navigateTo(views::ViewId id) {
        views::BaseView* next = nullptr;

        switch (id) {
            case views::ViewId::Login: {
                next = _login;
                break;
            }
            case views::ViewId::Game:{
                next = _openGL;
                break;
            }
            case views::ViewId::MainMenu: {
                next = _mainMenu;
                break;
            }
        }

        if (!next || next == _active) 
            return;

        if (_active) 
            _active->deactivate();

        _pages->setCurrentWidget(next);
        _active = next;
        _active->activate();
    }

    void MainWindow::closeEvent(QCloseEvent *event) {
        if (_active->viewId() == views::ViewId::Game) {
            event->ignore();
        }
        else {
            event->accept();
        }
    }
}


