#include <QApplication>

#include "mainwindow.h"

int main(int argc, char* argv[]) {
    const QApplication app{argc, argv};
    QApplication::setApplicationName("Snake");
    QApplication::setApplicationVersion(SNAKE_VERSION);
    MainWindow window;
    window.show();
    return QApplication::exec();
}
