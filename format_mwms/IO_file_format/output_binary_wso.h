#ifndef OUTPUT_BINARY_WSO_H
#define OUTPUT_BINARY_WSO_H

#include <cstdint>
#include <string_view>
#include <vector>

class output_binary_wso
{
public:
    output_binary_wso();

    void u8(std::uint8_t d);
    void u16(std::uint16_t d);
    void u32(std::uint32_t d);
    void u64(std::uint64_t d);


    void str(std::string_view s){
        u16((uint16_t)s.size());
        buffer.insert(buffer.end(), s.begin(), s.end());
    }
    const std::vector<uint8_t>& data() const { return buffer; }

private:
    std::vector<std::uint8_t> buffer;
};

#endif // OUTPUT_BINARY_WSO_H
