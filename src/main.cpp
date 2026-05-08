#include "app/Application.h"
#include <QApplication>
#include <QByteArray>

int main(int argc, char* argv[]) {
    // Suppress Wayland-specific logging rules early via env var
    qputenv("QT_LOGGING_RULES", QByteArray("qt.qpa.wayland=false"));

    // If the platform plugin isn't forced by the environment, prefer xcb
    // to avoid some Wayland-only behavior. This is safe: if xcb isn't available,
    // Qt will fall back to the platform it can use.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", QByteArray("xcb"));
    }

    QApplication qtApp(argc, argv);
    app::Application app;
    return app.run();
}
