#include "mainwindow.h"
#include <QApplication>
#include "database.h" // Include your new database management file header tracks

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    Q_INIT_RESOURCE(resources); 
    // CALL THIS FIRST: Creates the database file automatically before generating layouts
    if (!initializeDatabase()) {
        return -1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
