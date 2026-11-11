#ifndef CELL_PLACE_H
#define CELL_PLACE_H
#include<memory>

class object_product;

class cell_place
{
    using text = std::string;


   // std::unique_ptr<object_product> current_product_in_cell; // bytes 8
    text unique_indeficator_cell = nullptr; // 4 bytes
    text zone; // 8 bytes
    text row; // 8 bytes
    text section; // 8 bytes
    text level; // 8 bytes
    short id_Shelving_in_warehouse; // 2 bytes

public:
    cell_place() = default;

};


#endif // CELL_PLACE_H
