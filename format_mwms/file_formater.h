#ifndef FILE_FORMATER_H
#define FILE_FORMATER_H


#include <any>
#include <cstdint>
#include <optional>
#include <qdebug.h>
#include <qlogging.h>
#include <string_view>
#include <unordered_map>
#include<string>
#include<optional>

class wms_seriaizable_base;
class file_formater;


template<typename T, typename Enable = void>
struct value_codec
{
    static_assert(sizeof(T)==0,"THIS TYPE IS NOT SERIALIZER");
};

template<>
struct value_codec<std::string>
{
    static std::string encode(const std::string& s)
    {
        return s;
    }
    static std::string decode(const std::string& s)
    {
        return s;
    }

};

class file_formater
{
    using serialization_u_map = std::unordered_map<std::string,std::any>;

public:

    template<typename Schema>
    static serialization_u_map serialize_data(const Schema& scheme)
    {
        serialization_u_map result;

        result.reserve(scheme.size());

        scheme.for_each([&result](auto schem, const auto& val){
            using c_bindind = typename decltype(schem)::type;
            using c_value_type = typename c_bindind::type;

            std::string_view key = c_bindind::name;

            result[std::string(key.begin(),key.end())] = value_codec<c_value_type>::encode(val);
        });
        return result;
    }

    template<typename Schema>
    static void deserialize_data(std::unordered_map<std::string,std::any>& result, const Schema& scheme)
    {

        scheme.for_each([&result](auto schem, const auto& val){
            using c_bindind = typename decltype(schem)::type;
            using c_value_type = typename c_bindind::type;
            std::string_view key = c_bindind::name;

            result[std::string(key.begin(),key.end())] = value_codec<c_value_type>::decode(val);
        });
    }


    std::optional<std::pair<std::string,std::any>>& decode_scheme(const std::unordered_map<std::string,std::any>& result);

};





#endif // FILE_FORMATER_H
