#ifndef REGISTRY_TYPE_VALUE_CODEC_H
#define REGISTRY_TYPE_VALUE_CODEC_H

#include "../condition_basic_pallet.h"
#include "IO_file_format/utils_binary_format.h"
#include <concepts>
#include <cstdint>
#include <string>

template<typename T>
struct value_codec
{
    static_assert(sizeof(T) == 0, "THIS TYPE IS NOT SERIALIZER");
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

template<>
struct value_codec<mwms::utilsBinary::binary_string>
{
    static void encode(const mwms::utilsBinary::binary_string& str, output_binary_device& writter, mwms::utilsBinary::string_pool& pool)
    {
        pool.add(str.value);
        writter.str(str.value);
    }

    static std::string decode(input_binary_wso& reader, const mwms::utilsBinary::string_pool& pool)
    {
        return std::string(pool.get(reader.u16_t()));
    }
};

template<typename T>
concept Integral = std::is_integral_v<T>;

template<Integral T>
struct value_codec<T>
{
    static std::string encode(const T data)
    {
        return std::to_string(data);
    }

    static T decode(const std::string& s)
    {
        if constexpr (std::is_same_v<T, bool>)
            return s == "1" || s == "true";
        else
            return static_cast<T>(std::stoll(s));
    }
};

// template<typename T>
// concept floating_type = std::floating_point<T>;

// template<floating_type T>
// struct value_codec<T>
// {
//     static std::string encode(const T data)
//     {
//         return std::to_string(data);
//     }

//     static T decode(const std::string& s)
//     {
//         return static_cast<T>(std::stold(s));
//     }
// };

template<>
struct value_codec<mwms::condition_basic_pallet::PalletType>
{
    static void encode(const mwms::condition_basic_pallet::PalletType pallete, output_binary_device& writter, mwms::utilsBinary::string_pool& pool)
    {
        return writter.u8(static_cast<std::uint8_t>(pallete));
    }

    static mwms::condition_basic_pallet::PalletType decode(const std::string& pair,input_binary_wso& writter, mwms::utilsBinary::string_pool& pool)
    {
        return static_cast<mwms::condition_basic_pallet::PalletType>(std::stoi(pair));
    }
};

template<>
struct value_codec<std::uint8_t> {
    static void encode(std::uint8_t v, output_binary_device& w, mwms::utilsBinary::string_pool&) {
        w.u8(v);
    }
    static std::uint8_t decode(input_binary_wso& r, const  mwms::utilsBinary::string_pool&&) {
        return r.u8_t();
    }
};

template<>
struct value_codec<std::uint16_t> {
    static void encode(std::uint16_t v, output_binary_device& w, mwms::utilsBinary::string_pool&) {
        w.u16(v);
    }
    static std::uint8_t decode(input_binary_wso& r, const  mwms::utilsBinary::string_pool&&) {
        return r.u16_t();
    }
};

template<>
struct value_codec<std::uint32_t> {
    static void encode(std::uint32_t v, output_binary_device& w, mwms::utilsBinary::string_pool&) {
        w.u32(v);
    }
    static std::uint8_t decode(input_binary_wso& r, const  mwms::utilsBinary::string_pool&&) {
        return r.u32_t();
    }
};

template<>
struct value_codec<std::uint64_t> {
    static void encode(std::uint8_t v, output_binary_device& w, mwms::utilsBinary::string_pool&) {
        w.u64(v);
    }
    static std::uint8_t decode(input_binary_wso& r, const  mwms::utilsBinary::string_pool&&) {
        return r.u64_t();
    }
};

#endif // REGISTRY_TYPE_VALUE_CODEC_H
