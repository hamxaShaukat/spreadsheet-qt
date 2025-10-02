#include <QApplication>
#include <QStringList>
#include <QSplashScreen>
#include <QPixmap>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QSplashScreen *splash = new QSplashScreen;
    splash->setPixmap(QPixmap(":/images/splashscreen.png"));
    splash->show();
    QStringList args = app.arguments();
    MainWindow mainWindow;
    if (args.count() > 1)
        mainWindow.open(args[1]);
    mainWindow.show();

    splash->finish(&mainWindow);
    delete splash;

    return app.exec();
}
