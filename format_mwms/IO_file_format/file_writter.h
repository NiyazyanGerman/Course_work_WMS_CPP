#ifndef FILE_WRITTER_H
#define FILE_WRITTER_H
#include <any>
#include<fstream>
#include"../file_worker_pool.h"
#include"../tags.h"
#include<thread>
#include"../file_formater.h"
#include<QThread>
#include"../registry_type_value_codec.h"

class file_writter
{
public:
    file_writter();

    template<typename SO>
    void write_async(const SO& serializble_object)
    {

        qDebug() << &pool << "THREAD ID " << QThread::currentThread();

        auto file = pool.try_get_file_object(mwms::tags::physical_topology_MWMS);
        if(file.has_value())
        {
           // std::this_thread::sleep_for(std::chrono::seconds(5));

            std::ofstream ofile(std::string(file.value()->value()),std::ios::out| std::ios::app);

            serializble_object.for_each([&ofile](auto schem, const auto& val){
                using c_bindind = typename decltype(schem)::type;
                using c_value_type = typename c_bindind::type;

                std::string_view key = c_bindind::name;

                ofile << key << ":" << value_codec<c_value_type>::encode(val) << "\n";
            });
        }
        else{
            qDebug() << "no value:";
        }

    }


private:
    file_worker_pool& pool = file_worker_pool::instance(mwms::tags::tags);

    //std::optional<file_path> file;
};

#endif // FILE_WRITTER_H
