#include "add_new_product_form.h"
#include "ui_add_new_product_form.h"
#include"ZXingQt.h"
#include<QPainter>

add_new_product_form::add_new_product_form(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::add_new_product_form)
    , op(std::make_unique<object_product>())
{
    ui->setupUi(this);
    //setAttribute(Qt::WA_DeleteOnClose);
    //op = std::make_unique<object_product>();

    connect(ui->lineEdit_barcode, &QLineEdit::textChanged, this, [this](const QString& barcode) {
        try {
            if (barcode.isEmpty()) {
                ui->label_barcode_preview->clear();
                return;
            }

            auto barcode_ = ZXingQt::Barcode::fromText(barcode, ZXingQt::BarcodeFormat::Code128);
            QImage barcodeImage = barcode_.toImage();

            const int textHeight = 24;
            const int padding    = 4;
            const int fontPx     = 16;

            QImage result(barcodeImage.width(),
                          barcodeImage.height() + textHeight + padding,
                          QImage::Format_ARGB32);
            result.fill(Qt::white);

            QPainter painter(&result);
            painter.setRenderHint(QPainter::Antialiasing, true);
            painter.setRenderHint(QPainter::TextAntialiasing, true);
            painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

            painter.drawImage(0, 0, barcodeImage);

            QFont font = painter.font();
            font.setPixelSize(fontPx);
            font.setBold(false);
            painter.setFont(font);
            painter.setPen(Qt::black);

            QRect textRect(0,
                           barcodeImage.height() + padding / 2,
                           result.width(),
                           textHeight);

            painter.drawText(textRect,
                             Qt::AlignHCenter | Qt::AlignVCenter,
                             barcode);

            painter.end();

            QSize targetSize = ui->label_barcode_preview->size();
            if (targetSize.isEmpty()) {
                targetSize = QSize(350, 120);
            }

            QPixmap pixmap = QPixmap::fromImage(
                result.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));

            ui->label_barcode_preview->setPixmap(pixmap);
        }
        catch (const std::invalid_argument& ia) {
            ui->label_barcode_preview->setText(ia.what());
        }
    });
}

add_new_product_form::~add_new_product_form()
{
    delete ui;
}

void add_new_product_form::on_buttonBox_accepted()
{
   // auto product = std::make_unique<object_product>();

    // ===== Вкладка 1. Основное =====
    op->client   = ui->lineEdit_client->text().toStdString();
    op->name     = ui->lineEdit_name->text().toStdString();
    op->sku      = ui->lineEdit_sku->text().toStdString();
    op->category = ui->comboBox_category->currentText().toStdString();
    op->tnved    = ui->lineEdit_tnved->text().toStdString();
    op->unit     = ui->comboBox_unit->currentText().toStdString();
    op->barcode  = ui->lineEdit_barcode->text().toStdString();

   // op= Вкладка 2. Логистика и габариты =====
    op->weight   = ui->lineEdit_weight->text().toDouble();
    op->dim_x    = ui->lineEdit_dim_x->text().toInt();
    op->dim_y    = ui->lineEdit_dim_y->text().toInt();
    op->dim_z    = ui->lineEdit_dim_z->text().toInt();
    op->in_box   = ui->lineEdit_in_box->text().toInt();
    op->temp     = ui->comboBox_temp->currentText().toStdString();

    // Тип паллеты — из comboBox_pallet
    switch (ui->comboBox_pallet->currentIndex())
    {
    case 1:  op->pallet = mwms::condition_basic_pallet::PalletType::EUR;  break;   // EUR-паллета
    case 2:  op->pallet = mwms::condition_basic_pallet::PalletType::FIN;  break;   // FIN-паллета
    case 3:  op->pallet = mwms::condition_basic_pallet::PalletType::USA;  break;   // USA-паллета
    default: op->pallet = mwms::condition_basic_pallet::PalletType::Unknown; break;   // Не указано
    }

    // ===== Вкладка 3. Тарифы и учёт =====
    op->tariff_group   = ui->comboBox_tariff_group->currentText().toStdString();
    op->storage_price  = ui->lineEdit_storage_price->text().toDouble();
    op->handling_price = ui->lineEdit_handling_price->text().toDouble();
    op->nds            = ui->comboBox_nds->currentText().toStdString();

    op->serial     = ui->checkBox_serial->isChecked();
    op->batch      = ui->checkBox_batch->isChecked();
    op->fragile    = ui->checkBox_fragile->isChecked();
    op->marking    = ui->checkBox_marking->isChecked();
    op->expiration = ui->checkBox_expiration->isChecked();

    op->serialize();


    accept();
}
