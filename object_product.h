#ifndef OBJECT_PRODUCT_H
#define OBJECT_PRODUCT_H
#include <cstdint>
#include <memory>
#include<QImage>
#include"core/wms_seriaizable_base.h"
#include"condition_basic_pallet.h"
#include "format_mwms/IO_file_format/file_writter.h"
#include"core/main_callback_header.h"
#include "format_mwms/IO_file_format/serialize_binary.h"
#include<memory>

class cell_place;



class object_product : public wms_seriaizable_base
{

    m_signal<> r;
    m_sender* s;

    using PT = mwms::condition_basic_pallet::PalletType;
  //  std::unique_ptr<cell_place> current_product_location; // very big 32 bytes
    using product_schema = schema<
        Binding<"owner", std::string>,
        Binding<"name", std::string>,
        Binding<"sku", std::string>,
        Binding<"category", std::string>,
        Binding<"tnved", std::string>,
        Binding<"unit", std::string>,
        Binding<"barcode", std::string>,

        Binding<"weight", uint16_t>,
        Binding<"dim_x", uint16_t>,
        Binding<"dim_y", uint16_t>,
        Binding<"dim_z", uint16_t>,
        Binding<"in_box", uint16_t>,
        Binding<"pallet", PT>,
        Binding<"temp", std::string>,

        Binding<"tariff_group", std::string>,
        Binding<"storage_price", uint16_t>,
        Binding<"handling_price", uint16_t>,
        Binding<"nds", std::string>
    >;

  product_schema ps;

public:
    std::string client;
    std::string name;
    std::string sku;
    std::string category;
    std::string tnved;
    std::string unit;
    std::string barcode;

    double  weight = 0.0;
    int     dim_x = 0, dim_y = 0, dim_z = 0;
    int     in_box = 0;
    PT pallet;
    std::string temp;

    std::string tariff_group;
    double  storage_price = 0.0;
    double  handling_price = 0.0;
    std::string nds;

    bool serial = false;
    bool batch = false;
    bool fragile = false;
    bool marking = false;
    bool expiration = false;
    void serialize();

    file_writter writter;

    serialize_binary* d;
public:
    object_product();

};

#endif // OBJECT_PRODUCT_H
