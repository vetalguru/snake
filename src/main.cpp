#include <QApplication>
#include <QIcon>

#include "mainwindow.h"

int main(int argc, char* argv[]) {
    const QApplication app{argc, argv};
    QApplication::setApplicationName("Snake");
    QApplication::setApplicationVersion(SNAKE_VERSION);
    QApplication::setDesktopFileName("snake");
    QApplication::setWindowIcon(QIcon{":/snake.png"});
    MainWindow window;
    window.show();
    return QApplication::exec();
}
