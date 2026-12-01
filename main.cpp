#include "mainwindow.h"
#include <QApplication>
#include"object_product.h"
#include"format_mwms/file_worker_pool.h"
#include<QTimer>
#include"warehouse_topology.h"
#include"format_mwms/IO_file_format/output_binary_device.h"
#include"format_mwms/IO_file_format/input_binary_device.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
      //object_product p;

    MainWindow w;
    //D.serialize();

    // output_binary_wso wso;
    // wso.str("ROMA");



    // for(auto& c : wso.data())
    // {
    //     qDebug() << c;
    // }

    // input_binary_wso wsoo(wso.data());


   // qDebug()<<wsoo.str();
//    warehouse_topology t;


    w.show();
    return QApplication::exec();
}
