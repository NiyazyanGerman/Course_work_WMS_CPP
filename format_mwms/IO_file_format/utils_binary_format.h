#ifndef UTILS_BINARY_FORMAT_H
#define UTILS_BINARY_FORMAT_H

#include <cstdint>
#include <deque>
#include <stdexcept>
#include <string_view>
#include<string>
#include <unordered_map>
#include"input_binary_device.h"
#include"output_binary_device.h"

namespace mwms::utilsBinary {

struct binary_string {
    std::string value;

    operator std::string()
    {
        return value;
    }
};

    struct string_pool
    {
        string_pool(const string_pool&) = delete;
        string_pool& operator=(const string_pool&) = delete;
        string_pool() = default;

        std::uint16_t add(std::string_view s)
        {

            if(auto it = strs.find(s); it != strs.end())
                return it->second;

            if (values.size() >= 65535)
                throw std::runtime_error("string_pool overflow");

            std::uint16_t id = values.size();
            values.emplace_back(s);
            strs.emplace(values.back(),id);
            return id;
        }

        std::string_view get(std::uint16_t d) const
        {
            return values.at(d);
        }

        std::size_t size() const { return values.size(); }
        const std::deque<std::string>& all() const { return values; }

        ~string_pool(){
            qDebug() << "~STRING POOL";
        }

    private:
        std::unordered_map<std::string_view,std::uint16_t> strs;
        std::deque<std::string> values;
    };




}
#endif // UTILS_BINARY_FORMAT_H
