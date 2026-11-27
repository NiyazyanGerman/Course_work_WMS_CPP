#ifndef ADD_NEW_PRODUCT_FORM_H
#define ADD_NEW_PRODUCT_FORM_H

#include "format_mwms/IO_file_format/file_writter.h"
#include <QDialog>
#include"object_product.h"
#include<memory>

namespace Ui {
class add_new_product_form;
}

class add_new_product_form : public QDialog
{
    Q_OBJECT
public:
    explicit add_new_product_form(QWidget *parent = nullptr);
    ~add_new_product_form();

public slots:
    void on_buttonBox_accepted();
private:
    Ui::add_new_product_form *ui;
    //std::unique_ptr<object_product> op;

    file_writter writter;
};

#endif // ADD_NEW_PRODUCT_FORM_H
