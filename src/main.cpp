#include <QApplication>
#include "app/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("RibbonBarDemo");
    app.setOrganizationName("Demo");

    MainWindow w;
    w.resize(1280, 800);
    w.show();

    return app.exec();
}
