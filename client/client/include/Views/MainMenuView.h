#pragma once
#include <QListWidget>
#include "Views/BaseView.h"
#include <QString>

#include "DTO/ChallengeDTO.h"

class QLineEdit;
class QLabel;
class QPushButton;

namespace client::views {
    class MainMenuView final : public BaseView {
        Q_OBJECT
    public:
        explicit MainMenuView(QWidget* parent = nullptr);
        ViewId viewId() const override { return ViewId::MainMenu;};
        void setChallenges(const std::vector<dto::ChallengeDTO>& challenges);
        std::optional<std::string> selectedChallengeId() const;

    signals:
        void startGame();
        void logout();
        void challengeRefreshRequested();
        void mapEditorRequested();
        void acceptChallenge(const std::string& challengeID, const std::string& mapid, int turnDuration, int weaponCount);
        void rejectChallenge(const std::string& challengeID);

    public slots:
        void showMessage(const QString& message, const QColor& color);

    protected:
        void showEvent(QShowEvent* event) override;
        void hideEvent(QHideEvent* event) override;

    private:
        void updateSelectionControls();
        void updateChallengeStyles();

        QListWidget* gamesList_ = nullptr;
        QTimer* refreshTimer_ = nullptr;
        QPushButton* acceptButton_ = nullptr;
        QPushButton* rejectButton_ = nullptr;
        QLabel* message_ = nullptr;

    };
}


