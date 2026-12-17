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

    // Açılış ekranı
    SplashScreen splash;
    splash.show();

    // 2 saniye sonra ana pencereyi aç
    QTimer::singleShot(2000, [&]() {
        MainWindow w;
        w.show();
        splash.finish(&w);
    });

    return app.exec();
}
