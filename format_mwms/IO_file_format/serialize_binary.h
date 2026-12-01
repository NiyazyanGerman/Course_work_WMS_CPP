#ifndef SERIALIZE_BINARY_H
#define SERIALIZE_BINARY_H
#include"utils_binary_format.h"
#include"output_binary_device.h"
#include<filesystem>
#include<fstream>
#include"../../core/wms_seriaizable_base.h"
#include <iostream>
#include <typeinfo>

class serialize_binary
{
public:
    serialize_binary() = default;

    template<typename SO>
    void serialize_batch(const SO& records, const std::string& filename = "file.txt")
    {

        output_binary_device w;

        //std::uint16_t field_count = 0;
        if(!is_First){
            w.u8('M'); w.u8('W'); w.u8('M'); w.u8('S'); w.u8('X');
            w.u16(1);
            w.u32(static_cast<std::uint32_t>(records.size()));
           // w.u32(static_cast<std::uint32_t>(pool.size()));
        }
        records.for_each([&](auto b, auto& v) {
            using c_bind = typename decltype(b)::type;
            using T = typename c_bind::type;

            qDebug() << typeid(T).name() <<" " << sizeof(T);

            if constexpr(std::is_same_v<T,std::string>)
            {

                value_codec<mwms::utilsBinary::binary_string>::encode(mwms::utilsBinary::binary_string{v}, w, pool);

            }
            else
            {
               // value_codec<T>::encode(v, w, pool);
                w.uT<T>(v);

            }

        });



        std::ofstream out(filename,std::ios::app | std::ios::binary);
        out.write(reinterpret_cast<const char*>(w.data().data()), w.data().size());
        out.close();
        is_First = true;

    }
private:
    static inline  mwms::utilsBinary::string_pool pool;
    static inline bool is_First = false;

};

#endif // SERIALIZE_BINARY_H
