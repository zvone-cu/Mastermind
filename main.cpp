#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include <QLoggingCategory>

int main(int argc, char *argv[])
{

    // Set the app style sheet
    QFile styleSheetFile(":/resources/Adaptic.qss");


    styleSheetFile.open(QFile::ReadOnly);
    QString styleSheet = QLatin1String(styleSheetFile.readAll());

    QApplication a(argc, argv);

    QLoggingCategory::defaultCategory()->setEnabled(QtDebugMsg, true);

    a.setStyleSheet(styleSheet);

    MainWindow w;
    w.show();

    w.drawBoard(6);

    return a.exec();

}
