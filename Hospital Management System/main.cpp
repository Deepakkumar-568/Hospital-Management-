#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    // Initialize Qt Application
    QApplication app(argc, argv);

    // Application Metadata
    app.setApplicationName("Hospital Management System");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("BTech CSE Mini Project");

    // Create and display the main window
    MainWindow window;
    window.show();

    return app.exec();
}
