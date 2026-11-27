#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"add_new_product_form.h"
#include "warehouse_topology.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , tct (nullptr)
    ,d(new m_sender())

{
    ui->setupUi(this);
    ui->tableWidget->horizontalHeader()->resizeSections(QHeaderView::ResizeToContents);
    tct = new TreeControllerTopology(ui->treeWidge_physical_topology, this);
    ui->treeWidge_physical_topology->clear();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_add_new_product_clicked()
{
    add_new_product_form* form = new add_new_product_form(this);
    form->exec();
}


void MainWindow::on_btn_generate_topology_clicked()
{

    std::string zone = ui->edit_z_name->text().toStdString();
    upair rows    = std::make_pair(ui->spin_rows_from->text().toUInt(), ui->spin_rows_end->text().toUInt());
    upair racks   = std::make_pair(ui->spin_rack_from->text().toUInt(), ui->spin_rack_end->text().toUInt());
    upair sec     = std::make_pair(ui->spin_s_from->text().toUInt(),    ui->spin_s_end->text().toUInt());
    upair tiers   = std::make_pair(ui->spin_t_from->text().toUInt(),    ui->spin_t_end->text().toUInt());
    upair cells   = std::make_pair(ui->spin_c_from->text().toUInt(),    ui->spin_c_end->text().toUInt());


 topology = std::make_unique<warehouse_topology>(
    zone,
    rows,
    racks,
    sec,
    tiers,
    cells
);






 auto con_id = topology->writed_finished.connect_slot([this](){
    qDebug() << "slot 1 start";

    tct->set_data(reader.read_object<warehouse_topology>(mwms::tags::physical_topology_MWMS));

    qDebug() << "slot 1 end";
 },d);



 topology->serialize();

 return;
}

