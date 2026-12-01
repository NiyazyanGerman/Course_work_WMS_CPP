#ifndef FILE_READER_H
#define FILE_READER_H
#include <any>
#include<fstream>
#include"../file_worker_pool.h"
#include<concepts>
#include"../file_formater.h"
#include<QThread>
#include"../../core/main_callback_header.h"
#include"../registry_type_value_codec.h"
#include"../../core/wms_seriaizable_base.h"

template <typename T>
concept HasSchema = requires(T a) {
    a.get_schema();
    std::derived_from<T,wms_seriaizable_base>;
};


class file_reader
{
public:

    inline static m_signal<> read_succeful;

    file_reader();

template<HasSchema TObjectReturn>
static TObjectReturn read_object(mwms::tags::TagId& file)
{

    qDebug() << &pool << "THREAD ID " << QThread::currentThread();

    auto ifile_ptr = pool.try_get_file_object(mwms::tags::physical_topology_MWMS);
   TObjectReturn return_value;

    if(ifile_ptr.has_value())
    {
        std::ifstream ifile(std::string(ifile_ptr.value()->value()));
        if(!ifile.is_open())
        {
            return return_value;
        }
        auto& schema = return_value.get_schema();

        std::unordered_map<std::string, std::string> parsed_data;
        std::string line;

        while (std::getline(ifile, line)) {
            auto sep_pos = line.find_first_of(mwms::tags::separator_file_formater);
            if (sep_pos == std::string::npos) continue;

            std::string key = line.substr(0, sep_pos);
            std::string value_str = line.substr(sep_pos + 1);

            parsed_data.emplace(std::move(key), std::move(value_str));
        }

        schema.for_each([&](auto schem, auto& value) {
            using c_binding = typename decltype(schem)::type;
            using Type = typename c_binding::type;

            auto it = parsed_data.find(std::string(c_binding::name));
            if (it != parsed_data.end()) {
                value = value_codec<Type>::decode(it->second);
            }
        });

    }

    read_succeful.emit_signal();

    return return_value;


}


private:
    static inline file_worker_pool& pool = file_worker_pool::instance(mwms::tags::tags);
};

#endif // FILE_READER_H
