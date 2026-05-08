#include "app/Application.h"

#include "gui/MainWindow.h"

namespace app {

int Application::run() {
    gui::MainWindow window;
    window.show();
    return 0;
}

} // namespace app
