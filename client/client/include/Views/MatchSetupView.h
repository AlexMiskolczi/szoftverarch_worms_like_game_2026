#pragma once

#include "Views/BaseView.h"

#include <QString>
#include <QStringList>
#include <QColor>

class QListWidget;
class QComboBox;
class QSpinBox;
class QPushButton;
class QLabel;
class QTimer;

namespace client::views {

    class MatchSetupView: public BaseView {
        Q_OBJECT

    public:
        explicit MatchSetupView(QWidget* parent = nullptr);
        ViewId viewId() const override { return ViewId::MatchSetup; };
        void activate() override;

    signals:
        void sendRequested(
            int opponentUserId,
            const QString& selectedMap,
            int turnLength,
            int weaponCount
        );
        void cancelRequested();

    public slots:
        void setListItems(
            const std::vector<std::pair<int32_t, std::string>>& items
        );

        void setDropdownItems(
            const std::vector<std::string>& items
        );
        void completeSend(bool success, const QString& message);

    private:
        void setBusy(bool busy);
        void updateSendEnabled();
        void updateSendAnimation();
        void showStatus(const QString& message, const QColor& color);

        QListWidget* itemList_ = nullptr;
        QComboBox* modeCombo_ = nullptr;
        QSpinBox* turnLength_ = nullptr;
        QSpinBox* weaponCount_ = nullptr;
        QPushButton* sendButton_ = nullptr;
        QPushButton* cancelButton_ = nullptr;
        QLabel* statusLabel_ = nullptr;
        QTimer* animationTimer_ = nullptr;
        bool busy_ = false;
        int animationFrame_ = 0;
    };

}
