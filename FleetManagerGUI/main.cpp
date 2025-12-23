#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    qDebug() << "main: start";
    QApplication app(argc, argv);
    qDebug() << "main: QApplication created";

    QFile styleSheetFile("c:/Users/zikor/OneDrive/Bureau/fleet_manager_project/FleetManagerGUI/style.qss");
    qDebug() << "main: looking for stylesheet" << styleSheetFile.fileName() << "exists?" << styleSheetFile.exists();
    if (styleSheetFile.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&styleSheetFile);
        QString styleSheet = stream.readAll();
        app.setStyleSheet(styleSheet);
        styleSheetFile.close();
        qDebug() << "main: stylesheet loaded (length)" << styleSheet.size();
    } else {
        qDebug() << "main: stylesheet not found/opened";
    }

    qDebug() << "main: about to create MainWindow";
    MainWindow window;
    qDebug() << "main: MainWindow constructed, isVisible()=" << window.isVisible();
    window.show();
    qDebug() << "main: window.show() called, isVisible()=" << window.isVisible();

    qDebug() << "main: entering app.exec()";
    int r = app.exec();
    qDebug() << "main: app.exec() returned" << r;
    return r;
}
