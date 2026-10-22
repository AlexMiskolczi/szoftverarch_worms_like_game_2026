//Just an example
#pragma once

#include <QMainWindow>

class QPushButton;
class QLabel;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    QPushButton* _httpButton = nullptr;
    QLabel* _statusLabel = nullptr;

    void testHttp();
};