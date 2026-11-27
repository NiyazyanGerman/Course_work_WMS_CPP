#ifndef OBJECT_PRODUCT_H
#define OBJECT_PRODUCT_H
#include <cstdint>
#include <memory>
#include<QImage>
#include"core/wms_seriaizable_base.h"
#include"condition_basic_pallet.h"
#include "format_mwms/IO_file_format/file_writter.h"

class cell_place;

#include <type_traits>
#include <string>

template<typename T>
concept Integral = std::is_integral_v<T>;


template<Integral T>
struct value_codec<T>
{
    static std::string encode(const T data)
    {
        return std::to_string(data);
    }

    static T decode(const std::string& s)
    {
        if constexpr (std::is_same_v<T, bool>)
            return s == "1" || s == "true";
        else if constexpr (std::is_integral_v<T>)
            return static_cast<T>(std::stoll(s));
        else
            return static_cast<T>(std::stod(s));
    }
};

template<>
struct value_codec<mwms::condition_basic_pallet::PalletType>
{
    static std::string encode(const mwms::condition_basic_pallet::PalletType pallete)
    {
        std::string result = std::to_string(static_cast<std::uint8_t>(pallete));

        return result;
    }

    static mwms::condition_basic_pallet::PalletType decode(const std::string& pair)
    {
        mwms::condition_basic_pallet::PalletType p = static_cast<mwms::condition_basic_pallet::PalletType>(std::stoi(pair));

        return p;
    }

};




class object_product : public wms_seriaizable_base
{

    using PT = mwms::condition_basic_pallet::PalletType;
  //  std::unique_ptr<cell_place> current_product_location; // very big 32 bytes
    using product_schema = schema<
        Binding<"client", std::string>,
        Binding<"name", std::string>,
        Binding<"sku", std::string>,
        Binding<"category", std::string>,
        Binding<"tnved", std::string>,
        Binding<"unit", std::string>,
        Binding<"barcode", std::string>,

        Binding<"weight", double>,
        Binding<"dim_x", uint16_t>,
        Binding<"dim_y", uint16_t>,
        Binding<"dim_z", uint16_t>,
        Binding<"in_box", uint16_t>,
        Binding<"pallet", PT>,
        Binding<"temp", std::string>,

        Binding<"tariff_group", std::string>,
        Binding<"storage_price", double>,
        Binding<"handling_price", double>,
        Binding<"nds", std::string>,

        Binding<"serial", bool>,
        Binding<"batch", bool>,
        Binding<"fragile", bool>,
        Binding<"marking", bool>,
        Binding<"expiration", bool>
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
public:
    object_product();

};

#endif // OBJECT_PRODUCT_H
