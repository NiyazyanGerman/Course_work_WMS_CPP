#include "object_product.h"
#include "core/main_callback_header.h"
#include <iostream>

#include<chrono>


void object_product::serialize()
{
    ps.set<"client">(this->client);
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

    ps.set<"serial">(this->serial);
    ps.set<"batch">(this->batch);
    ps.set<"fragile">(this->fragile);
    ps.set<"marking">(this->marking);
    ps.set<"expiration">(this->expiration);

    std::thread t([this]() {
        writter.write_async(ps);
        // m_sender s;
        // writed_finished.emit_signal();
    });

    t.join();

    return;

}
object_product::object_product() {





}
