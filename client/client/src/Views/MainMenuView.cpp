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
#include <QTimer>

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

        auto* gamesLabel = new QLabel("Challenges", panel);
        gamesLabel->setObjectName("fieldLabel");

        gamesList_ = new QListWidget(panel);
        gamesList_->setObjectName("gamesList");
        gamesList_->setSelectionMode(
            QAbstractItemView::SingleSelection
        );
        gamesList_->setMinimumHeight(210);
        gamesList_->setWordWrap(true);
        gamesList_->setSpacing(5);

        panelLayout->addWidget(gamesLabel);
        panelLayout->addWidget(gamesList_);
        panelLayout->addSpacing(10);

        auto* actionLayout = new QHBoxLayout();
        actionLayout->setSpacing(12);

        acceptButton_ = new QPushButton("ACCEPT", panel);
        acceptButton_->setObjectName("acceptButton");
        acceptButton_->setCursor(Qt::PointingHandCursor);
        acceptButton_->setEnabled(false);

        rejectButton_ = new QPushButton("REJECT", panel);
        rejectButton_->setObjectName("rejectButton");
        rejectButton_->setCursor(Qt::PointingHandCursor);
        rejectButton_->setEnabled(false);

        actionLayout->addWidget(rejectButton_);
        actionLayout->addWidget(acceptButton_);

        panelLayout->addLayout(actionLayout);

        message_ = new QLabel(panel);
        message_->setObjectName("errorLabel");
        message_->setAlignment(Qt::AlignCenter);
        message_->setWordWrap(true);
        message_->setMinimumHeight(20);

        auto* mapEditorButton = new QPushButton("Map Editor", panel);
        mapEditorButton->setObjectName("startButton");
        mapEditorButton->setCursor(Qt::PointingHandCursor);


        //Layout
        panelLayout->addWidget(startButton);
        panelLayout->addSpacing(10);
        panelLayout->addWidget(mapEditorButton);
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


        refreshTimer_ = new QTimer(this);
        refreshTimer_->setInterval(5000);

        connect(
            refreshTimer_,
            &QTimer::timeout,
            this,
            &MainMenuView::challengeRefreshRequested
        );


        connect(
            gamesList_,
            &QListWidget::itemSelectionChanged,
            this,
            [this]() {
                updateSelectionControls();
            }
        );

        connect(
            acceptButton_,
            &QPushButton::clicked,
            this,
            [this]() {
               const auto* item = gamesList_->currentItem();
                if (!item)
                    return;

                const auto challengeId = item->data(Qt::UserRole).toString().toStdString();
                const auto mapId = item->data(Qt::UserRole + 1).toString().toStdString();
                const auto turnSeconds = item->data(Qt::UserRole + 2).toInt();
                const auto weaponCount = item->data(Qt::UserRole + 3).toInt();
                emit acceptChallenge(challengeId,mapId,turnSeconds, weaponCount);
           }
        );

        connect(
            rejectButton_,
            &QPushButton::clicked,
            this,
            [this]() {
                if (const auto value = selectedChallengeId()) {
                    emit rejectChallenge(*value);
                }
            }
        );

        connect(
            gamesList_,
            &QListWidget::itemSelectionChanged,
            this,
            &MainMenuView::updateChallengeStyles
        );

        connect(
            mapEditorButton,
            &QPushButton::clicked,
            this,
            &MainMenuView::mapEditorRequested
        );

    }

    void MainMenuView::setChallenges(const std::vector<dto::ChallengeDTO>& challenges) {
        const auto previous = selectedChallengeId();

        {
            const QSignalBlocker blocker(gamesList_);
            gamesList_->clear();

            int selectedRow = -1;

            for (const auto& challenge : challenges) {

                auto* item = new QListWidgetItem(gamesList_);

                item->setData(
                    Qt::UserRole,
                    QString::fromStdString(challenge.id)
                );

                item->setData(
                    Qt::UserRole + 1,
                    QString::fromStdString(challenge.mapId)
                );

                item->setData(
                    Qt::UserRole + 2,
                    challenge.turnSeconds
                );

                item->setData(
                    Qt::UserRole + 3,
                    challenge.weaponCount
                );

                item->setSizeHint(QSize(0, 88));

                // Egyedi megjelenítés
                auto* card = new QWidget(gamesList_);
                card->setObjectName("challengeCard");
                card->setAttribute(Qt::WA_StyledBackground, true);

                // A kattintást a QListWidget kezelje
                card->setAttribute(
                    Qt::WA_TransparentForMouseEvents, true
                );

                auto* layout = new QVBoxLayout(card);
                layout->setContentsMargins(14, 10, 14, 10);
                layout->setSpacing(6);

                // Ellenfél neve
                auto* opponentLabel = new QLabel(
                    QString::fromStdString(challenge.opponent),
                    card
                );
                opponentLabel->setObjectName("challengeOpponent");

                // Meccsbeállítások
                auto* detailsLabel = new QLabel(
                    QString("Map: %1  |  Turn: %2s  |  Weapons: %3")
                        .arg(QString::fromStdString(challenge.mapId))
                        .arg(challenge.turnSeconds)
                        .arg(challenge.weaponCount),
                    card
                );
                detailsLabel->setObjectName("challengeDetails");

                layout->addWidget(opponentLabel);
                layout->addWidget(detailsLabel);

                gamesList_->setItemWidget(item, card);

                if (previous && *previous == challenge.id) {
                    selectedRow = gamesList_->count() - 1;
                }
            }

            if (selectedRow >= 0) {
                gamesList_->setCurrentRow(selectedRow);
            }
        }

        updateSelectionControls();
        updateChallengeStyles();
    }

    std::optional<std::string> MainMenuView::selectedChallengeId() const {
        const auto* item = gamesList_->currentItem();
        if (!item) {
            return std::nullopt;
        }
        return item->data(Qt::UserRole).toString().toStdString();
    }

    void MainMenuView::showEvent(QShowEvent* event) {
        BaseView::showEvent(event);

        refreshTimer_->start();
        emit challengeRefreshRequested();
    }

    void MainMenuView::hideEvent(QHideEvent* event) {
        BaseView::hideEvent(event);

        refreshTimer_->stop();
    }


    void MainMenuView::updateSelectionControls() {
        const bool hasSelection =
            gamesList_->currentItem() != nullptr;

        acceptButton_->setEnabled(hasSelection);
        rejectButton_->setEnabled(hasSelection);
    }

    void MainMenuView::updateChallengeStyles() {
        for (int i = 0; i < gamesList_->count(); ++i) {
            auto* item = gamesList_->item(i);
            auto* card = gamesList_->itemWidget(item);

            if (!card) continue;

            card->setProperty("selected", item->isSelected());

            card->style()->unpolish(card);
            card->style()->polish(card);
            card->update();
        }
    }

    void MainMenuView::showMessage(const QString& message, const QColor& color) {
        message_->setStyleSheet(QString("color: %1").arg(color.name()));
        message_->setText(message);
    }

}