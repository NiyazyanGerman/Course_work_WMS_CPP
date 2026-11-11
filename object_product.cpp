#include "object_product.h"
#include <iostream>

#include<chrono>
object_product::object_product() {



        std::cout << "1\n";
    using ProductSchema = schema<
        Binding<"document_type", std::string>,
        Binding<"date", std::time_t>,
        Binding<"copy", short>
        >;

        std::cout << "2\n";
        ProductSchema d;
        std::cout << "3\n";
        d.set<"copy">(3);
        std::cout << "4\n";
        file_formater formater;
        std::cout << "5\n";
        formater.formater(d);
        std::cout << "6\n";

}
