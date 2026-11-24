#pragma once
#include "Views/ViewTypes.h"
#include <QMainWindow>

#include "Views/MapEditorView.h"
#include "Views/MatchSetupView.h"


class QStackedWidget;
namespace client::views {
    class BaseView;
    class LoginView;
    class OpenGLView;
    class MainMenuView;
    class CharacterSelectionView;
}

namespace client::window {
    class MainWindow final : public QMainWindow {
        Q_OBJECT
    public:
        explicit MainWindow(QWidget* parent = nullptr);
        views::LoginView* loginView() const;
        views::OpenGLView* openGLView() const;
        views::MainMenuView* mainMenuView() const;
        views::MatchSetupView* matchSetupView() const;
        views::CharacterSelectionView* characterSelectionView() const;
        views::MapEditorView* mapEditorView() const;

    public slots:
        void navigateTo(views::ViewId id);

    protected:
        void closeEvent(QCloseEvent* event) override;

    private:
        QStackedWidget* _pages = nullptr;
        views::LoginView* _login = nullptr;
        views::OpenGLView* _openGL = nullptr;
        views::MainMenuView* _mainMenu = nullptr;
        views::BaseView* _active = nullptr;
        views::MatchSetupView* _matchSetup = nullptr;
        views::CharacterSelectionView* _characterSelection = nullptr;
        views::MapEditorView* _mapEditorView = nullptr;
    };
}


