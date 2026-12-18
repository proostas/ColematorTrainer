#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QCoreApplication::setApplicationName("ColematorTrainer");
    QCoreApplication::setOrganizationName("Stanislav Prokofyev");
    QApplication a(argc, argv);
    MainWindow::fixUp();
    MainWindow w;
    w.show();
    return a.exec();
}
