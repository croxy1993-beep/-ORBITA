#include "SplashScreen.h"

SplashScreen::SplashScreen()
    : QSplashScreen(QPixmap(":/images/orbita_logo.png")) {
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
}
