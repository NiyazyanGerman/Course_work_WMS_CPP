#include "output_binary_wso.h"

output_binary_wso::output_binary_wso() {}

void output_binary_wso::u8(std::uint8_t d)
{
    buffer.push_back(d);
}

void output_binary_wso::u16(std::uint16_t d)
{
    buffer.push_back(d & 0xFF);
    buffer.push_back(d >> 8);

}

void output_binary_wso::u32(std::uint32_t d)
{
    buffer.push_back(d & 0xFF);
    buffer.push_back((d >> 8) & 0xFF);
    buffer.push_back((d >> 16)& 0xFF);
    buffer.push_back((d >> 24)& 0xFF);


}
void output_binary_wso::u64(std::uint64_t d)
{
    buffer.push_back(d & 0xFF);
    buffer.push_back((d >> 8) & 0xFF);
    buffer.push_back((d >> 16)& 0xFF);
    buffer.push_back((d >> 24)& 0xFF);
    buffer.push_back((d >> 32)& 0xFF);
    buffer.push_back((d >> 40)& 0xFF);
    buffer.push_back((d >> 48)& 0xFF);
    buffer.push_back((d >> 56)& 0xFF);


}
