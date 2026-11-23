#ifndef WAREHOUSE_TOPOLOGY_H
#define WAREHOUSE_TOPOLOGY_H
#include <cstdint>
#include <format>
#include <ranges>
#include <string>
#include"core/wms_seriaizable_base.h"
#include<utility>
#include"format_mwms/file_formater.h"
#include"format_mwms/IO_file_format/file_writter.h"
#include"core/main_callback_header.h"


using u16 = std::uint16_t;
using upair = std::pair<u16,u16>;
class file_reader;

template<>
struct value_codec<upair>
{
    static std::string encode(const upair& pair)
    {
        std::string result = std::format("{}-{}",pair.first,pair.second);

        return result;
    }

    static upair decode(const std::string& pair)
    {
        auto data = pair | std::views::split('-');
        auto it = data.begin();

        std::string first((*it).begin(), (*it).end());
        ++it;
        std::string second((*it).begin(), (*it).end());

        auto p = std::make_pair(std::move(std::stoi(first)),std::move(std::stoi(second)));

        return p;
    }

};


class warehouse_topology : public wms_seriaizable_base
{

    friend class file_reader;

public:

    main_callback_header<> writed_finished;


    auto& get_schema() { return ts; }
    const auto& get_schema() const { return ts; }
    // template<typename SO>
    // void set_schema(const SO& s)
    // {
    //     this->ts& = s;
    // }

        // const auto& get_schema() const { return ts; }

    warehouse_topology(std::string z,
                       upair row,
                       upair r,
                       upair s,
                       upair st,
                       upair c)
        : zone(std::move(z))
        , rows(row)
        , rack(r)
        , sections(s)
        , stage(st)
        , cells(c)
    {}

    warehouse_topology();
    warehouse_topology(const warehouse_topology&)=default;
    warehouse_topology& operator=(const warehouse_topology&) = default;

    warehouse_topology(warehouse_topology&&) noexcept;
    warehouse_topology& operator=(warehouse_topology&&) noexcept = default;

    void serialize();

protected:

    void formater(std::any serializble_obkect) override;


private:
    std::string zone;
    upair rows;
    upair rack;
    upair sections;
    upair stage;
    upair cells;

    file_formater s_formater;

    using topology_schema = schema<
        Binding<"zone", std::string>,
        Binding<"rows", upair>,
        Binding<"rack", upair>,
        Binding<"section",upair>,
        Binding<"stage",upair>,
        Binding<"cell",upair>
    >;


    topology_schema ts;


    file_writter writter;
};

#endif // WAREHOUSE_TOPOLOGY_H
