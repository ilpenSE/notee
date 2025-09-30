#include "mainwindow.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // stylesheet'i yükle
    QFile ssfile(":/assets/style.qss");
    ssfile.open(QFile::ReadOnly);
    QString styleSheet = QLatin1String(ssfile.readAll());
    app.setStyleSheet(styleSheet);

    MainWindow w;
    w.show();
    return app.exec();
}
