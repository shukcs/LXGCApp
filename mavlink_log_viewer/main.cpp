#include <QApplication>
#include "MainWindow.h"
#pragma execution_character_set("utf-8")

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("MAVLink 日志查看器");

    MainWindow w;
    w.show();

    return app.exec();
}
