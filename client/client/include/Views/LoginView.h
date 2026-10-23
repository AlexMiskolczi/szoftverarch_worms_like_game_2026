#pragma once
#include "Views/BaseView.h"
#include <QString>
class QLineEdit;
class QLabel;

namespace client::views {
    class LoginView final : public BaseView {
        Q_OBJECT
    public:
        explicit LoginView(QWidget* parent = nullptr);
        ViewId viewId() const override { return ViewId::Login; };
        void activate() override;

    signals:
        void loginRequested(QString username, QString password);

    public slots:
        void showError(const QString& message);
        void clearForm();

    private:
        QLineEdit* username_ = nullptr;
        QLineEdit* password_ = nullptr;
        QLabel* error_ = nullptr;
    };
}


