#include <QApplication>
#include <QSurfaceFormat>
#include <enet/enet.h>
#include "Window/MainWindow.h"
#include "Controllers/AppController.h"
#include "Controllers/GameController.h"
#include <qmetatype.h>

#include "eNetTestServer/LocalTestServer.h"

#include <windows.h>

#include "Controllers/MapEditorController.h"
Q_DECLARE_METATYPE(glm::vec2)

Q_DECLARE_METATYPE(glm::mat4)
Q_DECLARE_METATYPE(glm::vec3)

int main(int argc, char* argv[])
{
    using namespace client;
    QApplication app(argc, argv);

    if (enet_initialize() != 0) {
        return EXIT_FAILURE;
    }
    // client::networking::LocalTestServer testServer(8080);
    // testServer.start();
    OutputDebugStringA("localserver");
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);

    QSurfaceFormat::setDefaultFormat(format);

    window::MainWindow window;
    controllers::MapEditorController editor(&window);
    controllers::AppController controller(&window, editor);
    controllers::GameController gameController(&window, controller);
    
    window.show();

    const int result = app.exec();
    // testServer.stop();
    enet_deinitialize();

    return result;
}