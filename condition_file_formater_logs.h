#ifndef CONDITION_FILE_FORMATER_LOGS_H
#define CONDITION_FILE_FORMATER_LOGS_H

#include<cstdint>

namespace wms::formater {

enum class severity : std::uint8_t
{
    Info = 0x10,
    Warning = 0x20,
    Erorr = 0x30,
    Critical = 0x40,
    Fatal = 0x50
};

enum class category : std::uint8_t
{
    less_binds = 0x01,
    lost_type = 0x02,
    incorrect_format_binding = 0x03

};

enum class code : std::uint16_t
{
    ok = 0x0000,
    n_very_good= 0x0001,
    very_bad = 0x0002
};

constexpr uint32_t make_error(const severity sev,const category cat,const code code_)
{


    return (static_cast<uint32_t>(sev) << 24 |
            static_cast<uint32_t>(cat) << 16 |
            static_cast<uint32_t>(code_));


}



}

#endif // CONDITION_FILE_FORMATER_LOGS_H
