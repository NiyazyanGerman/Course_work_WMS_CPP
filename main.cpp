#include "mainwindow.h"
#include <QApplication>
#include"object_product.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
      object_product p;
    MainWindow w;

    w.show();
    return QApplication::exec();
}
