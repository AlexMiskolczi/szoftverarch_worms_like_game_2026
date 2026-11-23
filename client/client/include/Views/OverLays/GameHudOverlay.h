
#pragma once

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QTimer>
#include <QString>

namespace client::views::overlays {

    class GameHudOverlay : public QWidget {
    public:
        explicit GameHudOverlay(QWidget* parent = nullptr);

        void updateHud(
            float playerHealth,
            float playerMaxHealth,
            float opponentHealth,
            float opponentMaxHealth,
            float remainingSeconds
        );

        void showMessage(const QString& message);

    private:
        QProgressBar* _playerHealthBar = nullptr;
        QProgressBar* _opponentHealthBar = nullptr;
        QLabel* _timerLabel = nullptr;
        QLabel* _messageLabel = nullptr;

        QTimer _messageTimer;
    };

}
