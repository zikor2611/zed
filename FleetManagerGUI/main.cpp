#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Load dark theme stylesheet
    QFile styleFile(":/styles/dark_theme.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(styleFile.readAll());
        app.setStyle(QStyleFactory::create("Fusion"));
        app.setStyleSheet(style);
        styleFile.close();
    }
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
