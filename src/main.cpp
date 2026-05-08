#include "app/Application.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication qtApp(argc, argv);
    app::Application app;
    return app.run();
}
