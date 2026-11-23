#ifndef TREECONTROLLERTOPOLOGY_H
#define TREECONTROLLERTOPOLOGY_H
#include "warehouse_topology.h"
#include<QTreeWidget>
#include"format_mwms/file_formater.h"
//#include"format_mwms/IO_file_format/file_reader.h"

class TreeControllerTopology : public QObject
{
    Q_OBJECT
public:
    TreeControllerTopology(QTreeWidget* tree,QObject* parent = nullptr);


    void set_data(const warehouse_topology& wt);


private:
    QTreeWidget* m_tree;
};

#endif // TREECONTROLLERTOPOLOGY_H
