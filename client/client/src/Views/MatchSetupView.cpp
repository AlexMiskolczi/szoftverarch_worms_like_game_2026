#include "Views/MatchSetupView.h"
#include <QComboBox>
#include <QFile>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPixmap>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QSpinBox>
#include <QStackedLayout>
#include <QTimer>
#include <QVBoxLayout>
#include <QDebug>

namespace client::views {

    MatchSetupView::MatchSetupView(QWidget* parent) : BaseView(parent) {
        setObjectName("matchSetupRoot");

        auto* stack = new QStackedLayout(this);
        stack->setContentsMargins(0, 0, 0, 0);
        stack->setStackingMode(QStackedLayout::StackAll);

        // Same background as the login view.
        auto* background = new QLabel(this);
        background->setPixmap(QPixmap(":/images/login_background.png"));
        background->setScaledContents(true);
        background->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        background->setMinimumSize(0, 0);
        stack->addWidget(background);

        auto* foreground = new QWidget(this);
        foreground->setAttribute(Qt::WA_TranslucentBackground);
        auto* foregroundLayout = new QVBoxLayout(foreground);
        foregroundLayout->setContentsMargins(24, 24, 24, 24);
        foregroundLayout->addStretch();

        auto* panel = new QWidget(foreground);
        panel->setObjectName("matchPanel");
        panel->setAttribute(Qt::WA_StyledBackground, true);
        panel->setMaximumWidth(940);

        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(36, 30, 36, 30);
        panelLayout->setSpacing(12);

        auto* title = new QLabel("MATCH SETUP", panel);
        title->setObjectName("screenTitle");
        auto* subtitle = new QLabel("Choose an opponent and configure your match.", panel);
        subtitle->setObjectName("screenSubtitle");
        panelLayout->addWidget(title);
        panelLayout->addWidget(subtitle);
        panelLayout->addSpacing(12);

        auto* content = new QHBoxLayout();
        content->setSpacing(28);

        // LEFT: dynamically populated list.
        auto* left = new QWidget(panel);
        auto* leftLayout = new QVBoxLayout(left);
        leftLayout->setContentsMargins(0, 0, 0, 0);
        leftLayout->setSpacing(9);

        auto* listLabel = new QLabel("Users", left);
        listLabel->setObjectName("fieldLabel");
        itemList_ = new QListWidget(left);
        itemList_->setObjectName("itemList");
        itemList_->setSelectionMode(QAbstractItemView::SingleSelection);
        itemList_->setMinimumHeight(330);
        leftLayout->addWidget(listLabel);
        leftLayout->addWidget(itemList_, 1);
        content->addWidget(left, 4);

        // RIGHT: dropdown + two manually editable integer fields.
        auto* right = new QWidget(panel);
        auto* rightLayout = new QVBoxLayout(right);
        rightLayout->setContentsMargins(0, 0, 0, 0);
        rightLayout->setSpacing(10);

        auto* modeLabel = new QLabel("Map", right);
        modeLabel->setObjectName("fieldLabel");
        modeCombo_ = new QComboBox(right);
        modeCombo_->setObjectName("modeCombo");
        rightLayout->addWidget(modeLabel);
        rightLayout->addWidget(modeCombo_);
        rightLayout->addSpacing(15);

        auto* numberRow = new QHBoxLayout();
        numberRow->setSpacing(14);

        auto makeNumberField = [right](
            const QString& caption,
           const QString& objectName,
           QSpinBox*& output,
           int min,
           int max
        ) -> QWidget* {
            auto* container = new QWidget(right);
            auto* layout = new QVBoxLayout(container);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->setSpacing(9);
            auto* label = new QLabel(caption, container);
            label->setObjectName("fieldLabel");
            output = new QSpinBox(container);
            output->setObjectName(objectName);
            output->setRange(min, max);
            output->setValue(min);
            output->setButtonSymbols(QAbstractSpinBox::NoButtons);
            output->setAlignment(Qt::AlignCenter);
            layout->addWidget(label);
            layout->addWidget(output);
            return container;
        };

        numberRow->addWidget(makeNumberField("Turn length in seconds", "firstNumber", turnLength_, 10, 60));
        numberRow->addWidget(makeNumberField("Weapon Count", "secondNumber", weaponCount_, 3, 10));
        rightLayout->addLayout(numberRow);
        rightLayout->addStretch();

        auto* buttons = new QHBoxLayout();
        buttons->setSpacing(12);
        cancelButton_ = new QPushButton("CANCEL", right);
        cancelButton_->setObjectName("cancelButton");
        cancelButton_->setCursor(Qt::PointingHandCursor);
        sendButton_ = new QPushButton("SEND", right);
        sendButton_->setObjectName("sendButton");
        sendButton_->setCursor(Qt::PointingHandCursor);
        buttons->addWidget(cancelButton_);
        buttons->addWidget(sendButton_);
        rightLayout->addLayout(buttons);
        content->addWidget(right, 5);

        panelLayout->addLayout(content);
        statusLabel_ = new QLabel(panel);
        statusLabel_->setObjectName("statusLabel");
        statusLabel_->setAlignment(Qt::AlignCenter);
        statusLabel_->setWordWrap(true);
        statusLabel_->setMinimumHeight(24);
        panelLayout->addWidget(statusLabel_);

        foregroundLayout->addWidget(panel, 0, Qt::AlignHCenter);
        foregroundLayout->addStretch();

        auto* shadow = new QGraphicsDropShadowEffect(panel);
        shadow->setBlurRadius(40);
        shadow->setOffset(0, 12);
        shadow->setColor(QColor(0, 0, 0, 160));
        panel->setGraphicsEffect(shadow);

        stack->addWidget(foreground);
        stack->setCurrentWidget(foreground);

        QFile styleFile(":/styles/match_setup.qss");
        if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        } else {
            qWarning() << "Failed to load match stylesheet:" << styleFile.errorString();
        }

        animationTimer_ = new QTimer(this);
        animationTimer_->setInterval(350);
        connect(animationTimer_, &QTimer::timeout,
                this, &MatchSetupView::updateSendAnimation);

        connect(itemList_, &QListWidget::itemSelectionChanged,
                this, &MatchSetupView::updateSendEnabled);
        connect(modeCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) { updateSendEnabled(); });

        connect(cancelButton_, &QPushButton::clicked,
                this, &MatchSetupView::cancelRequested);

        connect(
            sendButton_,
            &QPushButton::clicked,
            this,
            [this] {
                const auto* selected = itemList_->currentItem();

                if (busy_ || !selected || modeCombo_->currentIndex() < 0) {
                    return;
                }

                const int32_t opponentUserId = selected->data(Qt::UserRole).toInt();
                const QString selectedMap = modeCombo_->currentText();
                const int turnLength = turnLength_->value();
                const int weaponCount = weaponCount_->value();

                showStatus(
                    "Waiting for server response...",
                       QColor("#f5d69b")
                );

                setBusy(true);

                emit sendRequested(
                    opponentUserId,
                    selectedMap,
                    turnLength,
                    weaponCount
                );
            }
        );

        updateSendEnabled();
    }

    void MatchSetupView::activate() {
        BaseView::activate();
        itemList_->setFocus();
    }

    void MatchSetupView::setListItems(
        const std::vector<std::pair<int32_t, std::string>>& items
    ) {
        std::optional<int32_t> previous;

        if (const auto* selected = itemList_->currentItem()) {
            previous = selected->data(Qt::UserRole).toInt();
        }

        {
            const QSignalBlocker blocker(itemList_);
            itemList_->clear();

            int selectedRow = -1;

            for (const auto& [id, name] : items) {
                auto* item = new QListWidgetItem(
                    QString::fromStdString(name),
                    itemList_
                );

                item->setData(Qt::UserRole, id);

                if (previous && *previous == id) {
                    selectedRow = itemList_->count() - 1;
                }
            }

            if (!items.empty()) {
                itemList_->setCurrentRow(
                    selectedRow >= 0 ? selectedRow : 0
                );
            }
        }

        updateSendEnabled();
    }

    void MatchSetupView::setDropdownItems(
        const std::vector<std::string>& items
    ) {
    const QString previous = modeCombo_->currentText();

    {
        const QSignalBlocker blocker(modeCombo_);
        modeCombo_->clear();

        for (const auto& item : items) {
            modeCombo_->addItem(
                QString::fromStdString(item)
            );
        }

        if (!items.empty()) {
            const int match = modeCombo_->findText(previous);
            modeCombo_->setCurrentIndex(match >= 0 ? match : 0);
        }
    }

    updateSendEnabled();
}

    void MatchSetupView::completeSend(bool success, const QString& message) {
        if (!busy_) return;
        setBusy(false);
        if (success) {
            showStatus(message.isEmpty() ? "Request completed successfully." : message,
                       QColor("#8fe3a5"));
        } else {
            showStatus(message.isEmpty() ? "Request failed." : message,
                       QColor("#ff7777"));
        }
    }

    void MatchSetupView::setBusy(bool busy) {
        busy_ = busy;
        itemList_->setEnabled(!busy);
        modeCombo_->setEnabled(!busy);
        turnLength_->setEnabled(!busy);
        weaponCount_->setEnabled(!busy);
        cancelButton_->setEnabled(!busy);

        if (busy) {
            animationFrame_ = 0;
            updateSendAnimation();
            sendButton_->setEnabled(false);
            animationTimer_->start();
        } else {
            animationTimer_->stop();
            sendButton_->setText("SEND");
            updateSendEnabled();
        }
    }

    void MatchSetupView::updateSendEnabled() {
        sendButton_->setEnabled(!busy_
            && itemList_->currentItem() != nullptr
            && modeCombo_->currentIndex() >= 0
        );
    }

    void MatchSetupView::updateSendAnimation() {
        static const QStringList frames{ "Sending", "Sending.", "Sending..", "Sending..." };
        sendButton_->setText(frames[animationFrame_ % frames.size()]);
        ++animationFrame_;
    }

    void MatchSetupView::showStatus(const QString& message, const QColor& color) {
        statusLabel_->setText(message);
        statusLabel_->setStyleSheet(QString("color: %1;").arg(color.name()));
    }

}
