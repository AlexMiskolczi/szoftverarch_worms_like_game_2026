#include <QApplication>

#include "Views/MainWindow.h"

#include <enet/enet.h>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    if (enet_initialize() != 0) {
        return EXIT_FAILURE;
    }

    MainWindow window;
    window.show();

    const int result = app.exec();

    enet_deinitialize();

    return result;
}