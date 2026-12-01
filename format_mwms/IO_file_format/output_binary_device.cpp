#include "output_binary_device.h"

output_binary_device::output_binary_device() {}

void output_binary_device::u8(std::uint8_t d)
{
    buffer.push_back(d);
}

void output_binary_device::u16(std::uint16_t d)
{
    buffer.push_back(d & 0xFF);
    buffer.push_back(d >> 8);

}

void output_binary_device::u32(std::uint32_t d)
{
    buffer.push_back(d & 0xFF);
    buffer.push_back((d >> 8) & 0xFF);
    buffer.push_back((d >> 16)& 0xFF);
    buffer.push_back((d >> 24)& 0xFF);


}
void output_binary_device::u64(std::uint64_t d)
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
