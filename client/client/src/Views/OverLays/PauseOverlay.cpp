#include "Views/OverLays/PauseOverlay.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QFile>
#include <QDebug>

namespace client::views::overlays {

    PauseOverlay::PauseOverlay(QWidget* parent): QWidget(parent) {
        setObjectName("pauseOverlay");
        setAttribute(Qt::WA_StyledBackground, true);
        setFocusPolicy(Qt::StrongFocus);

        auto* rootLayout = new QVBoxLayout(this);
        rootLayout->setContentsMargins(24, 24, 24, 24);

        auto* panel = new QFrame(this);
        panel->setObjectName("pausePanel");
        panel->setMaximumWidth(440);
        panel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(40, 38, 40, 38);
        panelLayout->setSpacing(16);

        auto* resumeButton = new QPushButton("RESUME GAME", panel);
        resumeButton->setObjectName("primaryButton");

        auto* menuButton = new QPushButton("FORFEIT", panel);
        menuButton->setObjectName("secondaryButton");

        for (auto* button : {resumeButton, menuButton}) {
            button->setCursor(Qt::PointingHandCursor);
            button->setMinimumHeight(48);
        }

        panelLayout->addWidget(resumeButton);
        panelLayout->addSpacing(8);
        panelLayout->addWidget(menuButton);

        rootLayout->addWidget(panel, 0, Qt::AlignCenter);

        auto* shadow = new QGraphicsDropShadowEffect(panel);
        shadow->setBlurRadius(45);
        shadow->setOffset(0, 12);
        shadow->setColor(QColor(0, 0, 0, 170));

        panel->setGraphicsEffect(shadow);

        QFile styleFile(":/styles/pause_overlay.qss");

        if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        }
        else {
            qWarning() << "Failed to load pause overlay stylesheet:"
                << styleFile.errorString();
        }

        
        connect(
            resumeButton,
            &QPushButton::clicked,
            this,
            &PauseOverlay::resumeRequested
        );

        connect(
            menuButton,
            &QPushButton::clicked,
            this,
            &PauseOverlay::forfeit
        );
    }

}