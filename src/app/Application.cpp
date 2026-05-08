#include "app/Application.h"

#include "gui/MainWindow.h"
#include <QApplication>

namespace app {

int Application::run() {
    gui::MainWindow window;
    window.show();
    return qApp->exec();
}

} // namespace app
