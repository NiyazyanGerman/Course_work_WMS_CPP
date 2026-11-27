#ifndef CELL_PLACE_H
#define CELL_PLACE_H
#include<memory>
#include<cstdint>

class object_product;

class cell_place
{


    //text unique_indeficator_cell = nullptr;
    std::string zone;
    std::uint8_t row;
    std::uint8_t section;
    std::uint8_t level;
    std::uint8_t id_Shelving_in_warehouse;

public:
    cell_place() = default;

};


#endif // CELL_PLACE_H
