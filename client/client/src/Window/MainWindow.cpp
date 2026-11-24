#include "Window/MainWindow.h"

#include <qevent.h>

#include "Views/BaseView.h"
#include "Views/LoginView.h"
#include "Views/OpenGLView.h"
#include "Views/MainMenuView.h"
#include <QStackedWidget>
#include "Views/CharacterSelectionView.h"


namespace client::window {
    MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
        _pages = new QStackedWidget(this);
        _login = new views::LoginView(_pages);
        _openGL = new views::OpenGLView(_pages);
        _mainMenu = new views::MainMenuView(_pages);
        _matchSetup = new views::MatchSetupView(_pages);
        _characterSelection = new views::CharacterSelectionView(_pages);
        _mapEditorView = new views::MapEditorView(_pages);
        _pages->addWidget(_login);
        _pages->addWidget(_openGL);
        _pages->addWidget(_mainMenu);
        _pages->addWidget(_matchSetup);
        _pages->addWidget(_characterSelection);
        _pages->addWidget(_mapEditorView);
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

    views::MatchSetupView *MainWindow::matchSetupView() const {
        return _matchSetup;
    }

    views::CharacterSelectionView *MainWindow::characterSelectionView() const {
        return _characterSelection;
    }

    views::MapEditorView *MainWindow::mapEditorView() const {
        return _mapEditorView;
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
            case views::ViewId::MatchSetup: {
                next = _matchSetup;
                break;
            }
            case views::ViewId::CharacterSelection: {
                next = _characterSelection;
                break;
            }
            case views::ViewId::MapEditor: {
                next = _mapEditorView;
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
        if (_active->viewId() == views::ViewId::Game || _active->viewId() == views::ViewId::CharacterSelection || _active->viewId() == views::ViewId::MatchSetup) {
            event->ignore();
        }
        else {
            event->accept();
        }
    }
}


