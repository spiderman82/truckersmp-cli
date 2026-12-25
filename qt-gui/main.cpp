#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("TruckersMP-Qt");
    app.setOrganizationName("spiderman82");
    app.setApplicationVersion("1.0");

    MainWindow window;
    window.show();

    return app.exec();
}
