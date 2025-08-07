#include "mainwindow.h"
#include <databasemodel.h>
#include <programcontroller.h>

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    DatabaseModel datamodel;

    ProgramController controller(&datamodel,&w);
    w.show();

    return a.exec();
}
