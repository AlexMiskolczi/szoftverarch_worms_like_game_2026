#include "Views/LoginView.h"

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

    LoginView::LoginView(QWidget* parent): BaseView(parent) {
        setObjectName("loginRoot");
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
        panel->setObjectName("loginPanel");
        panel->setAttribute(Qt::WA_StyledBackground, true);
        panel->setFixedWidth(420);
        auto* panelLayout = new QVBoxLayout(panel);
        panelLayout->setContentsMargins(38, 36, 38, 36);
        panelLayout->setSpacing(15);

        // Username
        auto* usernameLabel = new QLabel("USERNAME", panel);
        usernameLabel->setObjectName("fieldLabel");
        username_ = new QLineEdit(panel);
        username_->setPlaceholderText("Enter your username");
        username_->setClearButtonEnabled(true);

        // Password
        auto* passwordLabel = new QLabel("PASSWORD", panel);
        passwordLabel->setObjectName("fieldLabel");
        password_ = new QLineEdit(panel);
        password_->setPlaceholderText("Enter your password");
        password_->setEchoMode(QLineEdit::Password);

        // Error label
        error_ = new QLabel(panel);
        error_->setObjectName("errorLabel");
        error_->setAlignment(Qt::AlignCenter);
        error_->setWordWrap(true);
        error_->setMinimumHeight(20);

        // Login button
        auto* loginButton = new QPushButton("Login",panel);
        loginButton->setObjectName("loginButton");
        loginButton->setCursor(Qt::PointingHandCursor);

        auto* registerButton = new QPushButton("Register", panel);
        registerButton->setObjectName("registerButton");
        registerButton->setCursor(Qt::PointingHandCursor);

   
        //Layout
        panelLayout->addWidget(usernameLabel);
        panelLayout->addWidget(username_);
        panelLayout->addSpacing(5);
        panelLayout->addWidget(passwordLabel);
        panelLayout->addWidget(password_);
        panelLayout->addWidget(error_);
        panelLayout->addSpacing(10);
        panelLayout->addWidget(loginButton);
        panelLayout->addWidget(registerButton);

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
        QFile styleFile(":/styles/login.qss");

        if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        }
        else {
            qWarning() << "Failed to load login stylesheet:" << styleFile.errorString();
        }

        connect(
            loginButton,
            &QPushButton::clicked,
            this,
            [this]() {
                emit loginRequested(
                    username_->text(),
                    password_->text()
                );
            }
        );

        connect(
            registerButton,
            &QPushButton::clicked,
            this,
            [this]() {
                emit registerRequested(
                    username_->text(),
                    password_->text()
                );
            }
        );

        connect(
            password_,
            &QLineEdit::returnPressed,
            loginButton,
            &QPushButton::click
        );

        connect(
            username_,
            &QLineEdit::returnPressed,
            password_,
            QOverload<>::of(&QLineEdit::setFocus)
        );
    }

    void LoginView::activate() {
        BaseView::activate();
        username_->setFocus();
    }

    void LoginView::showMessage(const QString& message, const QColor& color) {
        error_->setStyleSheet(QString("color: %1").arg(color.name()));
        error_->setText(message);
    }

    void LoginView::clearForm() {
        password_->clear();
        error_->clear();
    }

}