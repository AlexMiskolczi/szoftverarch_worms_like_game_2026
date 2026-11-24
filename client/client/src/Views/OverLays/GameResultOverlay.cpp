
#include "Views/OverLays/GameResultOverlay.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QFile>
#include <QDebug>
#include <QStyle>
#include <QSizePolicy>

namespace client::views::overlays {

GameResultOverlay::GameResultOverlay(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("gameResultOverlay");
    setAttribute(Qt::WA_StyledBackground, true);
    setFocusPolicy(Qt::StrongFocus);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 24, 24, 24);

    auto* panel = new QFrame(this);
    panel->setObjectName("resultPanel");
    panel->setMaximumWidth(440);
    panel->setSizePolicy(
        QSizePolicy::Preferred,
        QSizePolicy::Preferred
    );

    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(40, 38, 40, 38);
    panelLayout->setSpacing(16);

    // Result title
    _resultTitle = new QLabel("VICTORY!", panel);
    _resultTitle->setObjectName("resultTitle");
    _resultTitle->setAlignment(Qt::AlignCenter);

    // Result subtitle
    _resultSubtitle = new QLabel(panel);
    _resultSubtitle->setObjectName("resultSubtitle");
    _resultSubtitle->setAlignment(Qt::AlignCenter);
    _resultSubtitle->setWordWrap(true);

    // Exit button
    auto* exitButton = new QPushButton(
        "EXIT TO MAIN MENU",
        panel
    );
    exitButton->setObjectName("primaryButton");
    exitButton->setCursor(Qt::PointingHandCursor);
    exitButton->setMinimumHeight(48);

    panelLayout->addWidget(_resultTitle);
    panelLayout->addWidget(_resultSubtitle);
    panelLayout->addSpacing(20);
    panelLayout->addWidget(exitButton);

    rootLayout->addWidget(panel, 0, Qt::AlignCenter);

    // Shadow
    auto* shadow = new QGraphicsDropShadowEffect(panel);
    shadow->setBlurRadius(45);
    shadow->setOffset(0, 12);
    shadow->setColor(QColor(0, 0, 0, 170));

    panel->setGraphicsEffect(shadow);

    // Stylesheet
    QFile styleFile(":/styles/game_result_overlay.qss");

    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    }
    else {
        qWarning() << "Failed to load game result stylesheet:"
                   << styleFile.errorString();
    }

    connect(
        exitButton,
        &QPushButton::clicked,
        this,
        &GameResultOverlay::exitToMainMenuRequested
    );

    setResult(false);
}

void GameResultOverlay::setResult(bool won)
{
    if (won) {
        _resultTitle->setText("VICTORY!");
        _resultSubtitle->setText(
            "Congratulations! You won the match!"
        );
    }
    else {
        _resultTitle->setText("DEFEAT");
        _resultSubtitle->setText(
            "Game over! Better luck next time!"
        );
    }

    _resultTitle->setProperty("won", won);

    _resultTitle->style()->unpolish(_resultTitle);
    _resultTitle->style()->polish(_resultTitle);
    _resultTitle->update();
}

}
