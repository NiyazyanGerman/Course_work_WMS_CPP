#ifndef OUTPUT_BINARY_DEVICE_H
#define OUTPUT_BINARY_DEVICE_H

#include <cstdint>
#include <qdebug.h>
#include <qlogging.h>
#include <string_view>
#include <vector>

class output_binary_device
{
public:
    output_binary_device();

    template<typename T>
    void uT(T data)
    {

        for (std::size_t i = 1; i < sizeof(T)-1 ; ++i) {
            if constexpr(std::is_enum_v<T>)
            {
                buffer.push_back(static_cast<std::uint8_t>((static_cast<std::uint8_t>(data) >> (8 * i)) & 0xFF));
            }else
            {

                buffer.push_back(static_cast<std::uint8_t>((data >> (8 * i)) & 0xFF));
            }
        }

    }


    void u8(std::uint8_t d);
    void u16(std::uint16_t d);
    void u32(std::uint32_t d);
    void u64(std::uint64_t d);


    void str(std::string_view s){
        u16((uint16_t)s.size());
        buffer.insert(buffer.end(), s.begin(), s.end());

    }

    const std::vector<uint8_t>& data() const { return buffer; }
    void raw(const std::vector<std::uint8_t>& bytes) {
        buffer.insert(buffer.end(), bytes.begin(), bytes.end());
    }

private:
    std::vector<std::uint8_t> buffer;
};

#endif // OUTPUT_BINARY_DEVICE_H
