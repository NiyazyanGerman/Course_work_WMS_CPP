#include "TreeControllerTopology.h"
#include <qobject.h>

TreeControllerTopology::TreeControllerTopology(QTreeWidget *tree, QObject *parent)
    : m_tree(tree)
{}

void TreeControllerTopology::set_data(const warehouse_topology &wt)
{
    qDebug() << "start data";

    const auto& ts = wt.get_schema();

    QTreeWidgetItem* root = new QTreeWidgetItem(m_tree);

    root->setText(0,QString::fromStdString(ts.get<0>().value));

    ts.for_each([&root](auto id,const auto& value){
        using c_bind = typename decltype(id)::type;
        using v_type = typename c_bind::type;


        new QTreeWidgetItem(root, QStringList() <<QString::fromStdString(value_codec<v_type>::encode(value)));

    });

    qDebug() << "end data";

    return;
}
