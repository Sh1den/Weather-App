#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow w;
    w.setFixedSize(470, 240);
    w.setWindowTitle(QStringLiteral("What's the Weather"));
    w.show();
    return app.exec();
}
