#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"TreeControllerTopology.h"

class warehouse_topology;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btn_add_new_product_clicked();

    void on_btn_generate_topology_clicked();

private:
    Ui::MainWindow *ui;
    std::unique_ptr<warehouse_topology> topology;
    TreeControllerTopology tct;
};
#endif // MAINWINDOW_H
