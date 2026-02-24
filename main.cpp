#include "mainwindow.h"
#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Настройки приложения
    app.setApplicationName("Function Analyzer");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("YourName");
    
    // Создание и показ главного окна
    MainWindow window;
    window.show();
    
    return app.exec();
}
