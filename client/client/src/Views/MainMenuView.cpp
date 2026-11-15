#include "Views/MainMenuView.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QStackedLayout>
#include <QPixmap>
#include <QSizePolicy>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QFile>

namespace client::views {

    MainMenuView::MainMenuView(QWidget* parent) : BaseView(parent) {
        setObjectName("mainMenuRoot");
        //Layout
        auto* stackLayout = new QStackedLayout(this);
        stackLayout->setContentsMargins(0, 0, 0, 0);
        stackLayout->setStackingMode(QStackedLayout::StackAll);

        // Background
        auto* background = new QLabel(this);
        background->setPixmap(QPixmap(":/images/login_background.png"));
        background->setScaledContents(true);
        background->setSizePolicy(
            QSizePolicy::Ignored,
            QSizePolicy::Ignored
        );
        background->setMinimumSize(0, 0);
        stackLayout->addWidget(background);

        // Foreground
        auto* foreground = new QWidget(this);
        foreground->setAttribute(Qt::WA_TranslucentBackground);
        auto* foregroundLayout = new QVBoxLayout(foreground);
        foregroundLayout->setContentsMargins(24, 24, 24, 24);
        foregroundLayout->addStretch();

        //Login panel
        auto* panel = new QWidget(foreground);
        panel->setObjectName("mainMenuPanel");
        panel->setAttribute(Qt::WA_StyledBackground, true);
        panel->setFixedWidth(420);
        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(38, 36, 38, 36);
        panelLayout->setSpacing(15);

        // start
        auto* startButton = new QPushButton("Start Game", panel);
        startButton->setObjectName("startButton");
        startButton->setCursor(Qt::PointingHandCursor);

        //logout
        auto logoutBUtton = new QPushButton("Logout", panel);
        logoutBUtton->setObjectName("logoutButton");
        logoutBUtton->setCursor(Qt::PointingHandCursor);


        //Layout
        panelLayout->addWidget(startButton);
        panelLayout->addSpacing(10);
        panelLayout->addWidget(logoutBUtton);

        // Center panel
        foregroundLayout->addWidget(panel, 0, Qt::AlignHCenter);
        foregroundLayout->addStretch();

        // Shadow
        auto* shadow = new QGraphicsDropShadowEffect(panel);
        shadow->setBlurRadius(40);
        shadow->setOffset(0, 12);
        shadow->setColor(QColor(0, 0, 0, 160));

        panel->setGraphicsEffect(shadow);
        stackLayout->addWidget(foreground);
        stackLayout->setCurrentWidget(foreground);

        // Styles
        QFile styleFile(":/styles/main_menu.qss");

        if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        }
        else {
            qWarning() << "Failed to load main menu stylesheet:" << styleFile.errorString();
        }

        connect(
            startButton,
            &QPushButton::clicked,
            this,
            &MainMenuView::startGame
        );

        connect(
            logoutBUtton,
            &QPushButton::clicked,
            this,
            &MainMenuView::logout
        );
    }
}