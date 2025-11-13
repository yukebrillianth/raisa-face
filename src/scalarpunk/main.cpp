#include <QApplication>
#include <QScreen>
#include <QDebug>
#include "Scalar_punk_widget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    RobotEyes w;

    // Determine target display index from command-line or env var
    int displayIndex = -1;
    for (int i = 1; i < argc; ++i) {
        QString arg = QString::fromUtf8(argv[i]);
        if (arg == "--display" || arg == "-d") {
            if (i + 1 < argc) {
                displayIndex = QString::fromUtf8(argv[++i]).toInt();
            }
        } else if (arg.startsWith("--display=")) {
            displayIndex = arg.section('=', 1, 1).toInt();
        }
    }

    // Environment variable override if not provided on CLI
    if (displayIndex < 0) {
        QByteArray env = qgetenv("SCALARPUNK_DISPLAY");
        if (!env.isEmpty()) displayIndex = QString::fromUtf8(env).toInt();
    }

    // If a valid display index was selected, move the window to that screen
    const QList<QScreen*> screens = QGuiApplication::screens();
    if (displayIndex >= 0 && !screens.isEmpty()) {
        if (displayIndex < 0 || displayIndex >= screens.size()) {
            qWarning() << "Requested display index" << displayIndex << "is out of range (0.." << screens.size()-1 << "). Using primary screen.";
        } else {
            QScreen *screen = screens.at(displayIndex);
            QRect geom = screen->geometry();
            // Place window on the selected screen and size to that screen
            w.setGeometry(geom);
            qDebug() << "Showing on display" << displayIndex << "with geometry" << geom;
        }
    }

    // Show fullscreen so the window occupies the entire (selected) screen
    w.showFullScreen();
    return app.exec();
}
