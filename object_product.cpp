#include "object_product.h"
#include "core/main_callback_header.h"
#include <iostream>

#include<chrono>
#include"format_mwms/IO_file_format/serialize_binary.h"
#include"format_mwms/IO_file_format/output_binary_device.h"
#include<thread>

void object_product::serialize()
{



    ps.set<"owner">(this->client);
    ps.set<"name">(this->name);
    ps.set<"sku">(this->sku);
    ps.set<"category">(this->category);
    ps.set<"tnved">(this->tnved);
    ps.set<"unit">(this->unit);
    ps.set<"barcode">(this->barcode);

    ps.set<"weight">(this->weight);
    ps.set<"dim_x">(this->dim_x);
    ps.set<"dim_y">(this->dim_y);
    ps.set<"dim_z">(this->dim_z);
    ps.set<"in_box">(this->in_box);
    ps.set<"pallet">(this->pallet);
    ps.set<"temp">(this->temp);

    ps.set<"tariff_group">(this->tariff_group);
    ps.set<"storage_price">(this->storage_price);
    ps.set<"handling_price">(this->handling_price);
    ps.set<"nds">(this->nds);

    r.emit_signal();


}
object_product::object_product() {


    s = new m_sender();
    d = new serialize_binary();
    auto id = this->r.connect_slot([this](){
        qDebug() << "sigm";
        std::thread t([this]() mutable {
            d->serialize_batch(ps);
        });

        t.join();

    },s);

}
