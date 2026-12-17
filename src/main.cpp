#include <QApplication>
#include <QFile>
#include <QTimer>
#include "SplashScreen.h"
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ORBITA");

    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly))
        app.setStyleSheet(styleFile.readAll());

    SplashScreen splash;
    splash.show();

    MainWindow *w = new MainWindow();

    QTimer::singleShot(1500, [&]() {
        w->show();
        splash.finish(w);
    });

    return app.exec();
}
