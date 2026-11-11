#ifndef WAREHOUSE_TOPOLOGY_H
#define WAREHOUSE_TOPOLOGY_H
#include <cstdint>
#include <string>

class warehouse_topology
{
public:
    warehouse_topology() = default;

    warehouse_topology(const warehouse_topology&) = delete;
    warehouse_topology& operator=(const warehouse_topology&) = delete;

    warehouse_topology(warehouse_topology&&) noexcept = default;
    warehouse_topology& operator=(warehouse_topology&&) noexcept = default;

private:
    std::string zone;
    std::uint16_t rows;
    std::uint16_t sections;
    std::uint16_t stage;
    std::uint32_t cells;

};

#endif // WAREHOUSE_TOPOLOGY_H
