
#include "Views/OverLays/GameHudOverlay.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <algorithm>
#include <cmath>

namespace client::views::overlays {

GameHudOverlay::GameHudOverlay(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFocusPolicy(Qt::NoFocus);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 18, 24, 24);

    auto* topLayout = new QHBoxLayout();
    topLayout->setSpacing(20);

    // Player 1 health
    auto* playerContainer = new QWidget(this);
    auto* playerLayout = new QVBoxLayout(playerContainer);
    playerLayout->setContentsMargins(0, 0, 0, 0);

    auto* playerLabel = new QLabel("PLAYER 1", playerContainer);

    _playerHealthBar = new QProgressBar(playerContainer);
    _playerHealthBar->setObjectName("playerHealth");
    _playerHealthBar->setRange(0, 100);
    _playerHealthBar->setValue(100);
    _playerHealthBar->setFixedHeight(26);

    playerLayout->addWidget(playerLabel);
    playerLayout->addWidget(_playerHealthBar);

    playerContainer->setFixedWidth(240);

    // Timer
    _timerLabel = new QLabel("00:00", this);
    _timerLabel->setObjectName("turnTimer");
    _timerLabel->setAlignment(Qt::AlignCenter);
    _timerLabel->setMinimumWidth(110);

    // Player 2 health
    auto* opponentContainer = new QWidget(this);
    auto* opponentLayout = new QVBoxLayout(opponentContainer);
    opponentLayout->setContentsMargins(0, 0, 0, 0);

    auto* opponentLabel = new QLabel("PLAYER 2", opponentContainer);
    opponentLabel->setAlignment(Qt::AlignRight);

    _opponentHealthBar = new QProgressBar(opponentContainer);
    _opponentHealthBar->setObjectName("opponentHealth");
    _opponentHealthBar->setRange(0, 100);
    _opponentHealthBar->setValue(100);
    _opponentHealthBar->setFixedHeight(26);

    opponentLayout->addWidget(opponentLabel);
    opponentLayout->addWidget(_opponentHealthBar);

    opponentContainer->setFixedWidth(240);

    topLayout->addWidget(playerContainer);
    topLayout->addStretch();
    topLayout->addWidget(_timerLabel);
    topLayout->addStretch();
    topLayout->addWidget(opponentContainer);

    rootLayout->addLayout(topLayout);

    // Center message
    _messageLabel = new QLabel(this);
    _messageLabel->setObjectName("gameMessage");
    _messageLabel->setAlignment(Qt::AlignCenter);
    _messageLabel->setMinimumWidth(260);
    _messageLabel->setMaximumWidth(600);
    _messageLabel->setWordWrap(true);
    _messageLabel->hide();

    rootLayout->addStretch();
    rootLayout->addWidget(
        _messageLabel,
        0,
        Qt::AlignHCenter
    );
    rootLayout->addStretch();

    // Message timer
    _messageTimer.setSingleShot(true);
    _messageTimer.setInterval(1500);

    connect(
        &_messageTimer,
        &QTimer::timeout,
        _messageLabel,
        &QLabel::hide
    );

    setStyleSheet(R"(
        QLabel {
            color: white;
            font-size: 15px;
            font-weight: bold;
        }

        QProgressBar {
            background: rgba(0, 0, 0, 150);
            border: 2px solid rgba(255,255,255,100);
            border-radius: 8px;
            text-align: center;
            color: white;
            font-weight: bold;
        }

        QProgressBar#playerHealth::chunk {
            background: #34c759;
            border-radius: 5px;
        }

        QProgressBar#opponentHealth::chunk {
            background: #ff453a;
            border-radius: 5px;
        }

        QLabel#turnTimer {
            background: rgba(0, 0, 0, 170);
            border-radius: 10px;
            padding: 10px;
            color: white;
            font-size: 26px;
            font-weight: bold;
        }

        QLabel#gameMessage {
            background: rgba(15, 20, 35, 220);
            border: 1px solid rgba(255,255,255,80);
            border-radius: 12px;
            padding: 16px 24px;
            color: white;
            font-size: 22px;
            font-weight: bold;
        }
    )");
}

void GameHudOverlay::updateHud(
    float playerHealth,
    float playerMaxHealth,
    float opponentHealth,
    float opponentMaxHealth,
    float remainingSeconds
) {
    auto updateBar = [](QProgressBar* bar, float health, float maxHealth) {
        const float ratio = maxHealth > 0.0f
            ? std::clamp(health / maxHealth, 0.0f, 1.0f)
            : 0.0f;

        bar->setValue(
            static_cast<int>(std::round(ratio * 100.0f))
        );

        bar->setFormat(
            QString("%1 / %2 HP")
                .arg(std::round(std::max(0.0f, health)))
                .arg(std::round(std::max(0.0f, maxHealth)))
        );
    };

    updateBar(
        _playerHealthBar,
        playerHealth,
        playerMaxHealth
    );

    updateBar(
        _opponentHealthBar,
        opponentHealth,
        opponentMaxHealth
    );

    const int seconds = std::max(
        0,
        static_cast<int>(std::ceil(remainingSeconds))
    );

    _timerLabel->setText(
        QString("%1:%2")
            .arg(seconds / 60, 2, 10, QLatin1Char('0'))
            .arg(seconds % 60, 2, 10, QLatin1Char('0'))
    );
}

void GameHudOverlay::showMessage(const QString& message) {
    _messageTimer.stop();

    if (message.isEmpty()) {
        _messageLabel->hide();
        return;
    }

    _messageLabel->setText(message);
    _messageLabel->show();
    _messageTimer.start();
}

}
