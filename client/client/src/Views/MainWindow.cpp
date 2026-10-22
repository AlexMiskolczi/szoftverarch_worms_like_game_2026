#include "Views/MainWindow.h"

#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QString>

#include <cpr/cpr.h>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Game Client");
    resize(800, 600);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    _statusLabel = new QLabel("Ready", central);
    _httpButton = new QPushButton("Test HTTP", central);

    layout->addWidget(_statusLabel);
    layout->addWidget(_httpButton);
    layout->addStretch();

    setCentralWidget(central);

    connect(
        _httpButton,
        &QPushButton::clicked,
        this,
        &MainWindow::testHttp
    );
}

void MainWindow::testHttp()
{
    _statusLabel->setText("Sending request...");

    const auto response = cpr::Get(
        cpr::Url{ "https://httpbin.org/get" },
        cpr::Timeout{ 5000 }
    );

    if (response.error.code != cpr::ErrorCode::OK) {
        _statusLabel->setText(
            QString::fromStdString(response.error.message)
        );
        return;
    }

    _statusLabel->setText(
        QString("HTTP Status: %1").arg(response.status_code)
    );
}