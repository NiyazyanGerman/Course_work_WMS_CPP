#ifndef VALIDATE_SCHEMA_H
#define VALIDATE_SCHEMA_H
#include <any>
#include<optional>
#include <unordered_map>
#include<algorithm>
#include <string>
class validate_schema
{
    inline static constexpr std::string_view trimmed = "\n\t.!? ";

public:
    validate_schema();


    template<typename SO>
    static std::optional<bool> validate_format_scheme(const SO& serializble_object)
    {

        serializble_object.for_each([](auto object,auto& val){
            using c_bind = typename decltype(object)::type;
            using c_value_type = typename c_bind::type;
           std::string& key = c_bind::name;
            if (key.find_first_of(trimmed) != std::string_view::npos) {

                std::erase_if(key, [](char ch) {
                    return trimmed.find(ch) != std::string_view::npos;
                });


                if (key.empty()) return ;

            }


        });

        return {};

    }


};

#endif // VALIDATE_SCHEMA_H
