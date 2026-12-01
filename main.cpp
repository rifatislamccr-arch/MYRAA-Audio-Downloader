#include "MainWindow.h"
#include <QApplication>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("MYRAA Audio Downloader");
    QApplication::setOrganizationName("MYRAA");

    QFont font("Segoe UI", 10);
    app.setFont(font);

    MainWindow window;
    window.show();
    return app.exec();
}
