#ifndef INPUT_BINARY_DEVICE_H
#define INPUT_BINARY_DEVICE_H

#include <cstdint>
#include <span>
#include <string>
class input_binary_wso
{
public:
    input_binary_wso(std::span<const std::uint8_t> d) : data(d) {};


    std::uint8_t u8_t()
    {
        return data[pos++];
    }

   // 0001 1111 0100 // 500 & 1111 1111
   // 0000 1111 1111 //0000 1111 0100     // 244 pos 0
   // 0001 1111 0100 >> 8 // 0000 0000 0001 // pos 1

    std::uint16_t u16_t()
    {

        std::uint16_t v = (data[pos] | (data[pos + 1]) << 8); // 244 1111 0100 | 0000 00001 << 8 = 0001 0000 0000 | 0000 1111 0100 = 0001 1111 0100
        pos+=2;
        return v;
    }



    std::uint32_t u32_t()
    {
        std::uint32_t v = (data[pos] |
                (data[pos + 1] << 8) |
                ((data[pos + 2]) << 16) |
                (data[pos + 3]) << 24);
        pos+= 4;
        return v;


    }

    std::uint64_t u64_t()
    {std::uint64_t v = static_cast<std::uint64_t>(data[pos]) |
                    (static_cast<std::uint64_t>(data[pos + 1]) << 8) |
                    (static_cast<std::uint64_t>(data[pos + 2]) << 16) |
                    (static_cast<std::uint64_t>(data[pos + 3]) << 24) |
                    (static_cast<std::uint64_t>(data[pos + 4]) << 32) |
                    (static_cast<std::uint64_t>(data[pos + 5]) << 40) |
                    (static_cast<std::uint64_t>(data[pos + 6]) << 48) |
                    (static_cast<std::uint64_t>(data[pos + 7]) << 56);

        pos+= 8;
        return v;


    }

    std::string str(){

        auto n = u16_t();
        std::string s(reinterpret_cast<const char*>(data.data() + pos),n);
        pos+= n;
        return s;
    }
std::size_t c_pos() const
    {
    return pos;
    }
private:
    std::span<const std::uint8_t> data;
    size_t pos=0;
};

#endif // INPUT_BINARY_DEVICE_H
