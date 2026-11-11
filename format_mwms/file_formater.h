#ifndef FILE_FORMATER_H
#define FILE_FORMATER_H


#include <any>
#include <cstdint>
#include <unordered_map>
#include <format>



class wms_seriaizable_base;

#pragma pack(push,1)
class file_formater
{


    std::unordered_map<std::string_view,std::any> serialization_u_map;
    inline static constexpr char succeful_commit[7] = "COMMIT";
    inline static constexpr char start[6] = "START";
    inline static constexpr char end[4] = "END";


public:
    template<typename serializeble_scheme>
    file_formater formater(const serializeble_scheme& object);

    file_formater();

};
#pragma pack(pop)

template<typename serializeble_scheme>
file_formater file_formater::formater(const serializeble_scheme &object)
{

    object.for_each([](auto id, const auto& val) {
        using TargetBinding = typename decltype(id)::type;
        using ValueType = typename TargetBinding::type;

        std::string result_str = std::format("[ {} ] | VALUE: {} | VALUE TYPE: {}\n",
                                             std::string_view(TargetBinding::name),
                                             val,
                                             typeid(ValueType).name());

    });


    return {};
}



#endif // FILE_FORMATER_H
