#include "mainwindow.h"
#include <QApplication>
#include"object_product.h"
#include"format_mwms/file_worker_pool.h"
#include<QTimer>
#include"warehouse_topology.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
      //object_product p;

    MainWindow w;

//    warehouse_topology t;


    w.show();
    return QApplication::exec();
}
